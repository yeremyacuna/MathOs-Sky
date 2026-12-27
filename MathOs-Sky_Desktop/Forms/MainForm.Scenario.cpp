#include "MainForm.h"

namespace MathOsSky {
void MainForm::updateModeControls() {
    bool automatic = mode->SelectedIndex == 0;
    autoSettings->Visible = automatic;
    manualSettings->Visible = !automatic;
    personalizeButton->Enabled = scenarioGraph != nullptr && automatic;
    updateManualCount();
}

void MainForm::updateManualCount() {
    int count = 0;
    auto selectedNames = gcnew System::Collections::Generic::List<String^>();
    for (int i = 0; i < manualSelection->Length; ++i) {
        if (!manualSelection[i]) continue;
        ++count;
        selectedNames->Add(gcnew String(department(i).name));
    }
    manualSummary->Text = String::Join(L" · ",selectedNames->ToArray());
    manualCount->Text = count.ToString() + L" de 10 seleccionados (mín. 5)";
    manualCount->ForeColor = count > 10 ? System::Drawing::Color::FromArgb(180,35,24) : navy;
}

void MainForm::refreshCatalog() {
    filteringCatalog = true;
    catalog->BeginUpdate();
    try {
        catalog->Items->Clear();
        catalogIds->Clear();
        String^ query = catalogSearch->Text->Trim();
        auto compare = CultureInfo::GetCultureInfo(L"es-PE")->CompareInfo;
        auto options = CompareOptions::IgnoreCase | CompareOptions::IgnoreNonSpace;
        for (int id = 0; id < 24; ++id) {
            const auto& item = department(id);
            String^ text = gcnew String(item.name) + L" · " + gcnew String(item.capital);
            if (compare->IndexOf(text, query, options) < 0) continue;
            catalogIds->Add(id);
            catalog->Items->Add(text, manualSelection[id]);
        }
    } finally {
        catalog->EndUpdate();
        filteringCatalog = false;
    }
    updateManualCount();
    if (catalog->Items->Count == 0) manualCount->Text += L" · Sin coincidencias";
}

void MainForm::onSearch(Object^, EventArgs^) {
    refreshCatalog();
}

void MainForm::onManualCheck(Object^, ItemCheckEventArgs^ e) {
    if (filteringCatalog || e->Index < 0 || e->Index >= catalogIds->Count) return;
    int id = catalogIds[e->Index];
    bool selected = e->NewValue == System::Windows::Forms::CheckState::Checked;
    int count = 0;
    for each (bool isSelected in manualSelection) if (isSelected) ++count;
    if (selected && !manualSelection[id] && count >= 10) {
        e->NewValue = System::Windows::Forms::CheckState::Unchecked;
        status->Text = L"Máximo 10 departamentos. Desmarca uno antes de elegir otro.";
        return;
    }
    manualSelection[id] = selected;
    updateManualCount();
    if (scenarioGraph != nullptr) status->Text = L"Selección pendiente. Crea el escenario para aplicarla.";
}

void MainForm::onClearManual(Object^, EventArgs^) {
    Array::Clear(manualSelection, 0, manualSelection->Length);
    refreshCatalog();
    if (scenarioGraph != nullptr) status->Text = L"Selección pendiente. Crea el escenario para aplicarla.";
}

void MainForm::onPreferencesChanged(Object^, EventArgs^) {
    if (!changing && scenarioAvailable()) status->Text = L"Configuración pendiente. Crea un escenario para aplicarla.";
}

void MainForm::updateExplanation() {
    if (!scenarioGraph) {
        explanation->Text = L"Crea un escenario para ver sus cantidades.";
        return;
    }
    int count = scenarioGraph->getCantidadNodos();
    int canonical = 1;
    for (int i = 2; i < count; ++i) canonical *= i;
    canonical /= 2;
    explanation->Text = String::Format(L"{0} destinos · Origen: {1} · Prioridad: {2}\n({0} − 1)! / 2 = {3} candidatas canónicas.",
        gcnew array<Object^>{count,departmentName(origin->SelectedIndex),metric->Text,canonical});
    if (calculationState && !worker->IsBusy && calculationState->revision == revision) {
        explanation->Text += String::Format(L"\nEvaluadas: {0} · válidas: {1} · inválidas: {2}.",
            static_cast<int>(calculationState->result.cantidadCandidatos),static_cast<int>(calculationState->result.cantidadCiclosValidos),
            static_cast<int>(calculationState->result.cantidadCandidatos-calculationState->result.cantidadCiclosValidos));
    } else {
        explanation->Text += L"\nAún sin evaluación vigente; no se conoce cuántas son válidas.";
    }
}

void MainForm::onMode(Object^, EventArgs^) {
    if (changing || worker == nullptr || worker->IsBusy) return;
    int requested = mode->SelectedIndex;
    if (requested != currentMode && scenarioGraph != nullptr) {
        if (!confirmDiscard() || MessageBox::Show(
            L"Cambiar de modo descartará el escenario y sus conexiones. ¿Continuar?",
            L"Cambiar modo", System::Windows::Forms::MessageBoxButtons::YesNo,
            System::Windows::Forms::MessageBoxIcon::Warning) != System::Windows::Forms::DialogResult::Yes) {
            changing = true;
            mode->SelectedIndex = currentMode;
            changing = false;
            return;
        }
        invalidateResult(false);
        delete scenarioGraph;
        scenarioGraph = nullptr;
        departmentIds->clear();
        draftDirty = false;
        editingRepair = false;
        editedA = -1;
        editedB = -1;
        changing = true;
        origin->Items->Clear();
        pairA->Items->Clear();
        pairB->Items->Clear();
        changing = false;
        Array::Clear(manualSelection, 0, manualSelection->Length);
        refreshCatalog();
        refreshScenario();
        status->Text = L"Prepara los destinos de tu nuevo escenario.";
    }
    currentMode = requested;
    updateModeControls();
}

void MainForm::onPersonalize(Object^, EventArgs^) {
    if (!scenarioAvailable() || mode->SelectedIndex != 0 || !confirmDiscard()) return;
    Array::Clear(manualSelection, 0, manualSelection->Length);
    for (int id : *departmentIds) manualSelection[id] = true;
    changing = true;
    mode->SelectedIndex = 1;
    currentMode = 1;
    changing = false;
    refreshCatalog();
    invalidateResult(true);
    refreshScenario();
    updateModeControls();
    status->Text = L"Escenario personalizado: se conservaron destinos, origen y conexiones.";
}

void MainForm::invalidateResult(bool keepRepair) {
    ++revision;
    playbackTimer->Stop();
    playing = false;
    playback = nullptr;
    resultGraph->SetRoute(nullptr);
    delete calculationState;
    calculationState = nullptr;
    if (!keepRepair) {
        delete repairPlan;
        repairPlan = nullptr;
        repairStale = false;
    }
    candidateGrid->Rows->Clear();
    itineraryGrid->Rows->Clear();
    routeInfo->Text = L"Selecciona una ruta";
    candidatePage = 0;
    changing = true;
    pageNumber->Enabled = false;
    pageNumber->Value = 1;
    pageNumber->Maximum = 1;
    changing = false;
    pageInfo->Text = L"Sin candidatas";
    summary->Text = L"Escenario revisado. Calcula nuevamente.";
    playInfo->Text = L"Selecciona una ruta";
    playbackProgress->Value = 0;
    optimalRouteButton->Enabled = false;
    previousPageButton->Enabled = false;
    nextPageButton->Enabled = false;
    updatePlaybackControls();
    updateExplanation();
}

void MainForm::onRevision(Object^, EventArgs^) {
    if (changing || !scenarioAvailable()) return;
    // A new origin or metric does not alter draft weights. Retain unsaved input.
    invalidateResult(true);
    if (draftDirty) {
        auto draft = gcnew array<String^>(3);
        for (int i = 0; i < 3; ++i) draft[i] = weightInputs[i]->Text;
        refreshScenario();
        for (int i = 0; i < 3; ++i) weightInputs[i]->Text = draft[i];
        draftDirty = true;
        discardButton->Enabled = true;
    } else {
        refreshScenario();
    }
    status->Text = L"Origen o métrica actualizados; resultado invalidado.";
}

void MainForm::refreshScenario() {
    bool active = scenarioGraph != nullptr;
    origin->Enabled = active;
    calculateButton->Enabled = active;
    connectionEditor->Enabled = active;
    matrixKind->Enabled = active;
    optimalRouteButton->Enabled = false;
    pageNumber->Enabled = false;
    previousPageButton->Enabled = false;
    nextPageButton->Enabled = false;
    personalizeButton->Enabled = active && mode->SelectedIndex == 0;
    connectionGrid->Rows->Clear();
    if (!active) {
        updatePairEditor();
        summary->Text = L"Sin resultados. Calcula un recorrido.";
        graphInfo->Text = L"Conecta tus destinos · Sin escenario";
        plannerGraph->SetGraph(nullptr,nullptr,0);
        resultGraph->SetGraph(nullptr,nullptr,0);
        refreshMatrix(nullptr,nullptr);
        refreshRepair();
        updatePlaybackControls();
        updateExplanation();
        return;
    }
    int count = scenarioGraph->getCantidadNodos();
    int connectionCount = 0;
    auto names = gcnew array<String^>(count);
    auto edges = gcnew array<bool,2>(count,count);
    for (int i = 0; i < count; ++i) {
        names[i] = departmentName(i);
        for (int j = 0; j < count; ++j) edges[i,j] = scenarioGraph->hasConexion(i,j);
    }
    plannerGraph->SetGraph(names,edges,origin->SelectedIndex);
    resultGraph->SetGraph(names,edges,origin->SelectedIndex);
    for (int a = 0; a < count; ++a) {
        for (int b = a+1; b < count; ++b) {
            auto edge = scenarioGraph->getConexion(a,b);
            if (edge.existe) ++connectionCount;
            int row = connectionGrid->Rows->Add(gcnew array<Object^>{departmentName(a),departmentName(b),
                edge.existe ? formatWeight(edge.distancia) : gcnew String(L"—"),
                edge.existe ? formatWeight(edge.tiempo) : gcnew String(L"—"),
                edge.existe ? formatWeight(edge.costo) : gcnew String(L"—")});
            connectionGrid->Rows[row]->Tag = a*count+b;
        }
    }
    graphInfo->Text = String::Format(L"Conecta tus destinos · {0} destinos · {1} conexiones",count,connectionCount);
    refreshMatrix(nullptr,nullptr);
    updatePairEditor();
    refreshRepair();
    updatePlaybackControls();
    updateExplanation();
}

void MainForm::refreshMatrix(Object^, EventArgs^) {
    matrixGrid->Rows->Clear();
    matrixGrid->Columns->Clear();
    if (scenarioGraph == nullptr) return;
    int count = scenarioGraph->getCantidadNodos();
    addColumn(matrixGrid,L"node",L"Destino",scaled(110),110);
    for (int i = 0; i < count; ++i) addColumn(matrixGrid,i.ToString(),departmentName(i),scaled(90),90);
    for (int i = 0; i < count; ++i) {
        auto cells = gcnew array<Object^>(count+1);
        cells[0] = departmentName(i);
        for (int j = 0; j < count; ++j) {
            if (matrixKind->SelectedIndex == 0) {
                cells[j+1] = scenarioGraph->hasConexion(i,j) ? gcnew String(L"1") : gcnew String(L"0");
            } else if (i == j) {
                cells[j+1] = L"0";
            } else {
                auto selectedMetric = static_cast<Metrica>(matrixKind->SelectedIndex-1);
                cells[j+1] = scenarioGraph->hasConexion(i,j) ? formatWeight(scenarioGraph->getPeso(i,j,selectedMetric)) : gcnew String(L"—");
            }
        }
        matrixGrid->Rows->Add(cells);
    }
}

void MainForm::onCreateScenario(Object^, EventArgs^) {
    if (worker->IsBusy) return;
    try {
        std::vector<int> selected;
        bool automatic = mode->SelectedIndex == 0;
        if (automatic) {
            selected = selectDepartments(Decimal::ToInt32(quantity->Value),Decimal::ToUInt32(seed->Value));
        } else {
            for (int i = 0; i < manualSelection->Length; ++i) if (manualSelection[i]) selected.push_back(i);
        }
        if (selected.size() < 5 || selected.size() > 10) {
            MessageBox::Show(L"Selecciona entre 5 y 10 departamentos distintos.",L"Escenario inválido");
            return;
        }
        validateIds(selected);
        if (!confirmDiscard()) return;
        if (scenarioGraph != nullptr && MessageBox::Show(
            L"¿Reemplazar el escenario actual? Se descartarán sus conexiones y resultados.",
            L"Crear escenario",System::Windows::Forms::MessageBoxButtons::YesNo) != System::Windows::Forms::DialogResult::Yes) return;
        Grafo fresh = automatic ? generateScenario(selected,Decimal::ToUInt32(seed->Value),
            guarantee->Checked,Decimal::ToDouble(probability->Value)/100) : Grafo(static_cast<int>(selected.size()));
        auto replacement = new Grafo(fresh);
        invalidateResult(false);
        delete scenarioGraph;
        scenarioGraph = replacement;
        editingRepair = false;
        *departmentIds = selected;
        changing = true;
        origin->Items->Clear();
        pairA->Items->Clear();
        pairB->Items->Clear();
        for (int i = 0; i < static_cast<int>(departmentIds->size()); ++i) {
            origin->Items->Add(departmentName(i));
            pairA->Items->Add(departmentName(i));
            pairB->Items->Add(departmentName(i));
        }
        origin->SelectedIndex = 0;
        pairA->SelectedIndex = 0;
        pairB->SelectedIndex = 1;
        changing = false;
        refreshScenario();
        status->Text = L"Escenario creado · selecciona pares o calcula.";
    } catch (const std::exception&) {
        MessageBox::Show(L"No se pudo crear el escenario. Revisa la selección y los parámetros.",L"Escenario inválido");
    }
}
}
