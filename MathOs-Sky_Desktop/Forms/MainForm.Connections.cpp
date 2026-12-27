#include "MainForm.h"

namespace MathOsSky {
bool MainForm::confirmDiscard() {
    return !draftDirty || MessageBox::Show(L"Hay pesos sin guardar. ¿Descartar los cambios?",
        L"Borrador de conexión",System::Windows::Forms::MessageBoxButtons::YesNo,
        System::Windows::Forms::MessageBoxIcon::Warning) == System::Windows::Forms::DialogResult::Yes;
}

void MainForm::selectPair(int a, int b) {
    if (!scenarioAvailable() || a == b) return;
    if (a == editedA && b == editedB) {
        tabs->SelectedTab = plannerTab;
        plannerScroll->ScrollControlIntoView(connectionEditor);
        return;
    }
    if (!confirmDiscard()) return;
    editingRepair = false;
    changing = true;
    pairA->SelectedIndex = a;
    pairB->SelectedIndex = b;
    changing = false;
    tabs->SelectedTab = plannerTab;
    updatePairEditor();
    plannerScroll->ScrollControlIntoView(connectionEditor);
}

void MainForm::onPairChanged(Object^, EventArgs^) {
    if (changing || !scenarioAvailable()) return;
    if (pairA->SelectedIndex == editedA && pairB->SelectedIndex == editedB) return;
    if (!confirmDiscard()) {
        changing = true;
        pairA->SelectedIndex = editedA;
        pairB->SelectedIndex = editedB;
        changing = false;
        return;
    }
    editingRepair = false;
    updatePairEditor();
}

void MainForm::updatePairEditor() {
    // Keep a busy scenario unchanged, but always clear the editor when no scenario exists.
    if (scenarioGraph != nullptr && !scenarioAvailable()) return;
    bool active = scenarioGraph != nullptr;
    editedA = active ? pairA->SelectedIndex : -1;
    editedB = active ? pairB->SelectedIndex : -1;
    if (!active) editingRepair = false;
    bool valid = active && editedA >= 0 && editedB >= 0 && editedA != editedB;
    saveConnectionButton->Enabled = valid;
    estimateButton->Enabled = valid;
    validateButton->Enabled = valid;
    deleteConnectionButton->Enabled = false;
    discardButton->Enabled = false;
    loadingWeights = true;
    for (int i = 0; i < 3; ++i) {
        weightInputs[i]->Clear();
        weightInputs[i]->Enabled = valid;
        suggested[i]->Text = L"Modelo: —";
    }
    if (valid) {
        auto edge = scenarioGraph->getConexion(editedA,editedB);
        auto model = estimate(departmentIds->at(editedA),departmentIds->at(editedB));
        suggested[0]->Text = L"Modelo: " + model.distancia.ToString(L"0.##",CultureInfo::InvariantCulture) + L" km";
        suggested[1]->Text = L"Modelo: " + model.tiempo.ToString(L"0.##",CultureInfo::InvariantCulture) + L" min";
        suggested[2]->Text = L"Modelo: " + model.costo.ToString(L"0.##",CultureInfo::InvariantCulture) + L" S/";
        pairInfo->Text = edge.existe ? gcnew String(L"Conexión existente · pesos editables") : gcnew String(L"Sin conexión · usa el modelo o introduce pesos");
        deleteConnectionButton->Enabled = edge.existe;
        if (edge.existe) {
            weightInputs[0]->Text = edge.distancia.ToString(L"R",CultureInfo::InvariantCulture);
            weightInputs[1]->Text = edge.tiempo.ToString(L"R",CultureInfo::InvariantCulture);
            weightInputs[2]->Text = edge.costo.ToString(L"R",CultureInfo::InvariantCulture);
        }
    } else {
        pairInfo->Text = active ? gcnew String(L"Elige dos destinos distintos") :
            gcnew String(L"Crea un escenario para editar conexiones");
    }
    loadingWeights = false;
    draftDirty = false;
}

void MainForm::onWeightChanged(Object^, EventArgs^) {
    if (loadingWeights || !scenarioAvailable()) return;
    draftDirty = true;
    discardButton->Enabled = true;
    pairInfo->Text = L"Borrador · los cambios aún no se han guardado";
}

void MainForm::onDiscard(Object^, EventArgs^) {
    if (scenarioAvailable() && confirmDiscard()) updatePairEditor();
}

void MainForm::onPairRow(Object^, DataGridViewCellEventArgs^ e) {
    if (e->RowIndex < 0 || !scenarioAvailable()) return;
    int key = safe_cast<int>(connectionGrid->Rows[e->RowIndex]->Tag);
    int count = scenarioGraph->getCantidadNodos();
    selectPair(key/count,key%count);
}

void MainForm::onMatrixCell(Object^, DataGridViewCellEventArgs^ e) {
    if (e->RowIndex >= 0 && e->ColumnIndex > 0) selectPair(e->RowIndex,e->ColumnIndex-1);
}

void MainForm::onUseModelWeights(Object^, EventArgs^) {
    if (!scenarioAvailable() || editedA < 0 || editedB < 0 || editedA == editedB) return;
    auto model = estimate(departmentIds->at(editedA),departmentIds->at(editedB));
    weightInputs[0]->Text = model.distancia.ToString(L"R",CultureInfo::InvariantCulture);
    weightInputs[1]->Text = model.tiempo.ToString(L"R",CultureInfo::InvariantCulture);
    weightInputs[2]->Text = model.costo.ToString(L"R",CultureInfo::InvariantCulture);
}

bool MainForm::readWeights(double* values, bool& unusual) {
    if (!scenarioAvailable() || editedA < 0 || editedB < 0 || editedA == editedB) return false;
    auto model = estimate(departmentIds->at(editedA),departmentIds->at(editedB));
    double references[] = {model.distancia,model.tiempo,model.costo};
    auto fieldNames = gcnew array<String^>{L"Distancia",L"Tiempo",L"Costo"};
    unusual = false;
    for (int i = 0; i < 3; ++i) {
        double value;
        if (!Double::TryParse(weightInputs[i]->Text,NumberStyles::Float,CultureInfo::InvariantCulture,value)) value = Double::NaN;
        values[i] = value;
        auto level = assessWeight(i,value,references[i]);
        if (level == WeightLevel::Invalid) {
            auto rule = weightRule(i);
            MessageBox::Show(fieldNames[i] + L": rango permitido de " +
                formatWeight(std::max(rule.absoluteMin,references[i]*rule.allowedMin)) + L" a " +
                formatWeight(std::min(rule.absoluteMax,references[i]*rule.allowedMax)),L"Peso inválido (usa punto decimal)");
            weightInputs[i]->Focus();
            return false;
        }
        unusual |= level == WeightLevel::Unusual;
    }
    return true;
}

void MainForm::onValidate(Object^, EventArgs^) {
    double values[3];
    bool unusual = false;
    if (!readWeights(values,unusual)) return;
    pairInfo->Text = unusual ? gcnew String(L"Borrador permitido, con pesos atípicos. Confirma al guardar.") :
        gcnew String(L"Borrador válido · todavía no guardado");
}

void MainForm::onSaveConnection(Object^, EventArgs^) {
    double values[3];
    bool unusual = false;
    if (!readWeights(values,unusual)) return;
    if (unusual && MessageBox::Show(L"Hay pesos atípicos. ¿Confirmar?",L"Revisar pesos",
        System::Windows::Forms::MessageBoxButtons::YesNo,System::Windows::Forms::MessageBoxIcon::Warning)
        != System::Windows::Forms::DialogResult::Yes) return;
    int a = editedA, b = editedB;
    if (repairPlan && !scenarioGraph->hasConexion(a,b)) {
        bool planned = false;
        for (auto pair : repairPlan->conexionesFaltantes) {
            if (pair.origen == std::min(a,b) && pair.destino == std::max(a,b)) planned = true;
        }
        if (!planned) repairStale = true;
    }
    bool returnToRepair = editingRepair;
    editingRepair = false;
    scenarioGraph->addConexion(a,b,values[0],values[1],values[2]);
    invalidateResult(true);
    refreshScenario();
    status->Text = L"Conexión guardada · resultado invalidado.";
    if (returnToRepair && repairPlan) {
        tabs->SelectedTab = resultsTab;
        detailTabs->SelectedTab = repairTab;
        resultsScroll->ScrollControlIntoView(detailTabs);
    }
}

void MainForm::onDeleteConnection(Object^, EventArgs^) {
    if (!scenarioAvailable()) return;
    int a = editedA, b = editedB;
    if (a < 0 || b < 0 || a == b || !scenarioGraph->hasConexion(a,b) || !confirmDiscard()) return;
    if (MessageBox::Show(L"¿Eliminar conexión en ambos sentidos?",L"Confirmar",
        System::Windows::Forms::MessageBoxButtons::YesNo) != System::Windows::Forms::DialogResult::Yes) return;
    scenarioGraph->removeConexion(a,b);
    if (repairPlan) repairStale = true;
    invalidateResult(true);
    refreshScenario();
    status->Text = L"Conexión eliminada · resultado invalidado.";
}

void MainForm::refreshRepair() {
    repairGrid->Rows->Clear();
    repairCalculate->Enabled = false;
    repairProgress->Value = 0;
    if (!repairPlan || !scenarioGraph) {
        repairInfo->Text = L"Diagnóstico: sin propuesta activa";
        return;
    }
    int pending = 0, total = 0, count = scenarioGraph->getCantidadNodos();
    for (auto pair : repairPlan->conexionesFaltantes) {
        bool exists = scenarioGraph->hasConexion(pair.origen,pair.destino);
        if (!exists) ++pending;
        ++total;
        int row = repairGrid->Rows->Add(gcnew array<Object^>{departmentName(pair.origen),departmentName(pair.destino),
            exists ? gcnew String(L"Agregada") : gcnew String(L"Pendiente")});
        repairGrid->Rows[row]->Tag = pair.origen*count+pair.destino;
    }
    int originalPending = pending;
    for (std::size_t i = 1; i < repairPlan->rutaSugerida.size(); ++i) {
        int a = std::min(repairPlan->rutaSugerida[i-1],repairPlan->rutaSugerida[i]);
        int b = std::max(repairPlan->rutaSugerida[i-1],repairPlan->rutaSugerida[i]);
        if (scenarioGraph->hasConexion(a,b)) continue;
        bool found = false;
        for (auto pair : repairPlan->conexionesFaltantes) if (pair.origen == a && pair.destino == b) found = true;
        if (!found) {
            ++pending;
            int row = repairGrid->Rows->Add(gcnew array<Object^>{departmentName(a),departmentName(b),L"Faltante adicional"});
            repairGrid->Rows[row]->Tag = a*count+b;
        }
    }
    repairInfo->Text = L"Pendientes: " + pending.ToString() + L" · mínimo original: " + total.ToString() +
        (repairStale ? gcnew String(L" · mínimo por reevaluar") : String::Empty) +
        (pending == 0 ? gcnew String(L" · recorrido habilitado; vuelve a calcular") : String::Empty);
    repairProgress->Maximum = Math::Max(1,total);
    repairProgress->Value = total-originalPending;
    repairCalculate->Text = pending == 0 ? gcnew String(L"Encontrar mejor recorrido") : gcnew String(L"Actualizar recomendaciones");
    repairCalculate->Enabled = scenarioAvailable();
    resultGraph->SetRoute(routeArray(repairPlan->rutaSugerida));
}

void MainForm::onMissingRow(Object^, DataGridViewCellEventArgs^ e) {
    if (e->RowIndex < 0 || !scenarioAvailable()) return;
    int count = scenarioGraph->getCantidadNodos();
    int key = safe_cast<int>(repairGrid->Rows[e->RowIndex]->Tag);
    int a = key/count, b = key%count;
    selectPair(a,b);
    editingRepair = tabs->SelectedTab == plannerTab && editedA == a && editedB == b;
}
}
