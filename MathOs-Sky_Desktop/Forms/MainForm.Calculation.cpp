#include "MainForm.h"

namespace MathOsSky {
void MainForm::setBusy(bool busy) {
    scenarioSettings->Enabled = !busy;
    connectionEditor->Enabled = !busy && scenarioGraph != nullptr;
    plannerGraph->Editable = !busy;
    repairCalculate->Enabled = !busy && repairPlan != nullptr;
    cancelCalculationButton->Enabled = busy;
    progress->Visible = busy;
    updatePlaybackControls();
}

void MainForm::onCalculate(Object^, EventArgs^) {
    if (!scenarioAvailable() || !confirmDiscard()) return;
    if (draftDirty) updatePairEditor();
    invalidateResult(true);
    calculationState = new RunState(*scenarioGraph,origin->SelectedIndex,currentMetric(),revision);
    setBusy(true);
    progress->Value = 0;
    status->Text = L"Calculando rutas canónicas…";
    summary->Text = L"Calculando…";
    tabs->SelectedTab = resultsTab;
    resultsScroll->AutoScrollPosition = System::Drawing::Point(0,0);
    worker->RunWorkerAsync();
    progressTimer->Start();
}

void MainForm::executeCalculation(Object^, DoWorkEventArgs^ e) {
    try {
        calculationState->execute();
    } catch (const CancelledRun&) {
        e->Cancel = true;
    } catch (const std::exception& ex) {
        throw gcnew InvalidOperationException(gcnew String(ex.what()));
    }
}

void MainForm::onCancel(Object^, EventArgs^) {
    if (worker->IsBusy && calculationState) {
        calculationState->cancelled.store(true);
        cancelCalculationButton->Enabled = false;
        status->Text = L"Cancelando…";
    }
}

void MainForm::onCalculationProgress(Object^, EventArgs^) {
    if (calculationState && worker->IsBusy && !calculationState->cancelled.load()) {
        progress->Value = calculationState->percent.load();
        status->Text = (calculationState->phase.load() ? gcnew String(L"Diagnóstico · ") : gcnew String(L"Evaluación TSP · ")) +
            progress->Value.ToString() + L"%";
    }
}

void MainForm::calculationCompleted(Object^, RunWorkerCompletedEventArgs^ e) {
    progressTimer->Stop();
    setBusy(false);
    if (e->Cancelled || e->Error != nullptr || calculationState->cancelled.load() || calculationState->revision != revision) {
        status->Text = e->Error != nullptr ? gcnew String(L"No se pudo completar el cálculo.") : gcnew String(L"Cálculo cancelado");
        summary->Text = status->Text;
        delete calculationState;
        calculationState = nullptr;
    } else {
        auto& result = calculationState->result;
        status->Text = L"Cálculo terminado";
        summary->Text = String::Format(L"{0} candidatas · {1} válidas · {2} inválidas · {3}",
            gcnew array<Object^>{static_cast<int>(result.cantidadCandidatos),static_cast<int>(result.cantidadCiclosValidos),
                static_cast<int>(result.cantidadCandidatos-result.cantidadCiclosValidos),
                result.mejorRuta.empty() ? gcnew String(L"Sin ciclo") : formatWeight(result.mejorValor)+metricUnit()});
        if (!result.mejorRuta.empty()) summary->Text += L"\nTotales de esta ruta: " + routeTotals(result.mejorRuta);
        delete repairPlan;
        repairPlan = nullptr;
        repairStale = false;
        if (!result.cantidadCiclosValidos) {
            repairPlan = new ResultadoDiagnosticoHamiltoniano(calculationState->diagnosis);
            detailTabs->SelectedTab = repairTab;
        }
        refreshRepair();
        optimalRouteButton->Enabled = !result.mejorRuta.empty();
        showPage();
        if (optimalRouteButton->Enabled) loadPlayback(result.mejorRuta, -1);
    }
    updateExplanation();
    if (closing) Close();
}

void MainForm::showPage() {
    if (!calculationState || worker->IsBusy || calculationState->revision != revision) return;
    if (playing) onPause(nullptr,nullptr);
    auto& result = calculationState->result;
    auto bounds = pageBounds(result.rutas.size(),candidatePage);
    candidateGrid->Rows->Clear();
    double best = std::numeric_limits<double>::infinity();
    for (std::size_t i = 0; i < bounds.second; ++i) {
        auto& candidate = result.rutas[i];
        if (candidate.valida && candidate.valorTotal < best) best = candidate.valorTotal;
        if (i < bounds.first) continue;
        int row = candidateGrid->Rows->Add(gcnew array<Object^>{static_cast<int>(i)+1,routeText(candidate.ruta),
            candidate.valida ? gcnew String(L"Válida") : gcnew String(L"Inválida"),
            candidate.valida ? formatWeight(candidate.valorTotal)+metricUnit() : gcnew String(L"—"),
            std::isfinite(best) ? formatWeight(best)+metricUnit() : gcnew String(L"—")});
        candidateGrid->Rows[row]->Tag = static_cast<int>(i);
        candidateGrid->Rows[row]->Cells[2]->Style->ForeColor = candidate.valida ? System::Drawing::Color::FromArgb(19,122,80) : System::Drawing::Color::FromArgb(180,35,24);
    }
    int pages = static_cast<int>((result.rutas.size()+99)/100);
    changing = true;
    pageNumber->Enabled = pages > 1;
    pageNumber->Maximum = Decimal(std::max(1,pages));
    pageNumber->Value = Decimal(candidatePage+1);
    changing = false;
    pageInfo->Text = String::Format(L"Página {0}/{1} · {2}–{3}",gcnew array<Object^>{
        candidatePage+1,pages,static_cast<int>(bounds.first)+1,static_cast<int>(bounds.second)});
    previousPageButton->Enabled = candidatePage > 0;
    nextPageButton->Enabled = candidatePage+1 < pages;
}

void MainForm::onPage(Object^, EventArgs^) {
    if (changing || !calculationState || worker->IsBusy) return;
    candidatePage = Decimal::ToInt32(pageNumber->Value)-1;
    showPage();
}

void MainForm::onPrev(Object^, EventArgs^) {
    if (candidatePage > 0) { --candidatePage; showPage(); }
}

void MainForm::onNext(Object^, EventArgs^) {
    if (calculationState && !worker->IsBusy && (candidatePage+1)*100 < static_cast<int>(calculationState->result.rutas.size())) {
        ++candidatePage;
        showPage();
    }
}

void MainForm::onGridKey(Object^ sender, KeyEventArgs^ e) {
    if (e->KeyCode != System::Windows::Forms::Keys::Enter) return;
    auto gridControl = safe_cast<DataGridView^>(sender);
    if (gridControl->CurrentCell == nullptr) return;
    auto cell = gcnew DataGridViewCellEventArgs(gridControl->CurrentCell->ColumnIndex,gridControl->CurrentCell->RowIndex);
    if (gridControl == candidateGrid) onCandidate(gridControl,cell);
    else if (gridControl == connectionGrid) onPairRow(gridControl,cell);
    else if (gridControl == repairGrid) onMissingRow(gridControl,cell);
    else if (gridControl == matrixGrid) onMatrixCell(gridControl,cell);
    e->Handled = true;
    e->SuppressKeyPress = true;
}

void MainForm::onCandidate(Object^, DataGridViewCellEventArgs^ e) {
    if (e->RowIndex >= 0 && calculationState && !worker->IsBusy) {
        int index = safe_cast<int>(candidateGrid->Rows[e->RowIndex]->Tag);
        loadPlayback(calculationState->result.rutas[index].ruta,index);
        resultsScroll->ScrollControlIntoView(playbackLayout);
    }
}

void MainForm::onOptimal(Object^, EventArgs^) {
    if (calculationState && !worker->IsBusy && !calculationState->result.mejorRuta.empty()) {
        loadPlayback(calculationState->result.mejorRuta, -1);
        resultsScroll->ScrollControlIntoView(playbackLayout);
    }
}
}
