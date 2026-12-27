#include "MainForm.h"

namespace MathOsSky {
String^ MainForm::routeTotals(const std::vector<int>& route) {
    for (std::size_t i = 1; i < route.size(); ++i) {
        if (!scenarioGraph->hasConexion(route[i-1],route[i])) return L"Sin total: hay conexiones faltantes";
    }
    double distance = 0, time = 0, cost = 0;
    for (std::size_t i = 1; i < route.size(); ++i) {
        auto edge = scenarioGraph->getConexion(route[i-1],route[i]);
        distance += edge.distancia;
        time += edge.tiempo;
        cost += edge.costo;
    }
    return formatWeight(distance)+L" km · "+formatWeight(time)+L" min · "+formatWeight(cost)+L" S/";
}

void MainForm::loadPlayback(const std::vector<int>& route, int candidateIndex) {
    playback = routeArray(route);
    resultGraph->SetRoute(playback);
    itineraryGrid->Rows->Clear();
    auto trace = SolucionadorTSP::traceRuta(*scenarioGraph,route,currentMetric());
    routeInfo->Text = (trace.valida ? gcnew String(L"Ruta válida · ") : gcnew String(L"Ruta inválida · ")) +
        routeText(route)+L"\r\nTotales de esta misma ruta: "+routeTotals(route);
    if (candidateIndex >= 0 && calculationState != nullptr) {
        routeInfo->Text = L"Candidata " + (candidateIndex+1).ToString() + L" · " + routeInfo->Text;
        int bestIndex = -1;
        double bestValue = std::numeric_limits<double>::infinity();
        for (int i = 0; i <= candidateIndex; ++i) {
            const auto& candidate = calculationState->result.rutas[i];
            if (candidate.valida && candidate.valorTotal < bestValue) {
                bestIndex = i;
                bestValue = candidate.valorTotal;
            }
        }
        if (bestIndex >= 0) {
            routeInfo->Text += L"\r\nMejor parcial: candidata " + (bestIndex+1).ToString() + L" · " +
                routeText(calculationState->result.rutas[bestIndex].ruta) + L" · " + formatWeight(bestValue) + metricUnit();
        } else {
            routeInfo->Text += L"\r\nMejor parcial: todavía no hay ciclo válido.";
        }
    }
    std::vector<int> inverse(route.rbegin(),route.rend());
    routeInfo->Text += L"\r\nInverso equivalente (no se cuenta nuevamente): " + routeText(inverse);
    routeInfo->SelectionStart = 0;
    // The native trace stops on the first missing connection. Display all legs without
    // extending the verified prefix or treating an invalid route as a total of zero.
    for (std::size_t i = 1; i < route.size(); ++i) {
        int a = route[i-1], b = route[i];
        bool exists = scenarioGraph->hasConexion(a,b);
        String^ prefix = i <= trace.pasos.size() ? formatWeight(trace.pasos[i-1].valorAcumulado)+metricUnit() : gcnew String(L"—");
        itineraryGrid->Rows->Add(gcnew array<Object^>{static_cast<int>(i),departmentName(a),departmentName(b),
            exists ? formatWeight(scenarioGraph->getPeso(a,b,currentMetric()))+metricUnit() : gcnew String(L"Faltante"),prefix});
    }
    detailTabs->SelectedTab = itineraryTab;
    onReset(nullptr,nullptr);
}

void MainForm::updatePlaybackControls() {
    bool ready = playback != nullptr && playback->Length > 1 && scenarioAvailable();
    bool done = ready && segment >= playback->Length-1;
    bool blocked = ready && !done && !scenarioGraph->hasConexion(playback[segment],playback[segment+1]);
    playButton->Enabled = ready && !playing && !blocked;
    pauseButton->Enabled = ready && playing;
    resetPlaybackButton->Enabled = ready;
    nextLegButton->Enabled = ready && !blocked && !done;
    speed->Enabled = ready;
    playButton->Text = done ? gcnew String(L"▶ Reproducir de nuevo") :
        ready && (segment > 0 || fraction > 0) && !playing ? gcnew String(L"▶ Continuar") : gcnew String(L"▶ Reproducir");
}

void MainForm::onReset(Object^, EventArgs^) {
    playbackTimer->Stop();
    playing = false;
    segment = 0;
    fraction = 0;
    accumulated = 0;
    showFrame();
}

void MainForm::onPlay(Object^, EventArgs^) {
    if (!playback || !scenarioAvailable() || playing) return;
    if (segment >= playback->Length-1) onReset(nullptr,nullptr);
    if (!scenarioGraph->hasConexion(playback[segment],playback[segment+1])) { showFrame(); return; }
    playing = true;
    playbackClock->Restart();
    playbackTimer->Start();
    showFrame();
}

void MainForm::onPause(Object^, EventArgs^) {
    playbackTimer->Stop();
    playing = false;
    showFrame();
}

void MainForm::onAdvance(Object^, EventArgs^) {
    if (!playback || !scenarioAvailable()) return;
    onPause(nullptr,nullptr);
    playbackAdvance(1-fraction);
}

void MainForm::onTick(Object^, EventArgs^) {
    if (!playing || !playback) return;
    double elapsed = playbackClock->Elapsed.TotalMilliseconds;
    playbackClock->Restart();
    double multiplier = speed->SelectedIndex == 0 ? 0.5 : speed->SelectedIndex == 2 ? 2.0 : 1.0;
    playbackAdvance(elapsed*multiplier/1100);
}

void MainForm::onSpeed(Object^, EventArgs^) {
    if (playing) playbackClock->Restart();
}

void MainForm::playbackAdvance(double amount) {
    while (amount > 0 && segment < playback->Length-1) {
        int a = playback[segment], b = playback[segment+1];
        if (!scenarioGraph->hasConexion(a,b)) {
            playing = false;
            playbackTimer->Stop();
            break;
        }
        double step = std::min(amount,1-fraction);
        fraction += step;
        amount -= step;
        if (fraction >= 1) {
            accumulated += scenarioGraph->getPeso(a,b,currentMetric());
            ++segment;
            fraction = 0;
        }
    }
    if (segment >= playback->Length-1) {
        playing = false;
        playbackTimer->Stop();
    }
    showFrame();
}

void MainForm::showFrame() {
    if (!playback) { updatePlaybackControls(); return; }
    int count = playback->Length-1;
    bool done = segment >= count;
    resultGraph->SetFrame(done ? count-1 : segment,done ? 1 : fraction);
    playbackProgress->Value = static_cast<int>(Math::Min(1000.0,1000*(segment+fraction)/count));
    if (done) {
        playInfo->Text = L"Completado · regreso al origen · "+formatWeight(accumulated)+metricUnit();
        updatePlaybackControls();
        return;
    }
    int a = playback[segment], b = playback[segment+1];
    bool exists = scenarioGraph->hasConexion(a,b);
    if (!exists) { playing = false; playbackTimer->Stop(); }
    String^ state = !exists ? gcnew String(L"Bloqueado: conexión faltante") :
        playing ? gcnew String(L"Reproduciendo") : segment == 0 && fraction == 0 ? gcnew String(L"Listo") : gcnew String(L"Pausado");
    playInfo->Text = String::Format(L"{0} · tramo {1}/{2} · {3} → {4} · {5}",gcnew array<Object^>{
        state,segment+1,count,departmentName(a),departmentName(b),formatWeight(accumulated)+metricUnit()});
    updatePlaybackControls();
}
}
