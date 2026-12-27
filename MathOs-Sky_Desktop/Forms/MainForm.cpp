#include "MainForm.h"

namespace MathOsSky {
MainForm::MainForm() : scenarioGraph(nullptr), departmentIds(nullptr), calculationState(nullptr), repairPlan(nullptr),
    revision(0), changing(false), closing(false), playing(false), repairStale(false),
    candidatePage(0), segment(0), fraction(0), accumulated(0), currentMode(0), editedA(-1), editedB(-1) {
    departmentIds = new std::vector<int>();
    manualSelection = gcnew array<bool>(24);
    catalogIds = gcnew System::Collections::Generic::List<int>();
    navy = System::Drawing::Color::FromArgb(20,45,78);
    blue = System::Drawing::Color::FromArgb(29,78,216);
    bg = System::Drawing::Color::FromArgb(245,248,252);
    buildInterface();
    worker = gcnew BackgroundWorker();
    worker->DoWork += gcnew DoWorkEventHandler(this,&MainForm::executeCalculation);
    worker->RunWorkerCompleted += gcnew RunWorkerCompletedEventHandler(this,&MainForm::calculationCompleted);
    playbackTimer = gcnew System::Windows::Forms::Timer();
    playbackTimer->Interval = 25;
    playbackTimer->Tick += gcnew EventHandler(this,&MainForm::onTick);
    playbackClock = gcnew System::Diagnostics::Stopwatch();
    progressTimer = gcnew System::Windows::Forms::Timer();
    progressTimer->Interval = 80;
    progressTimer->Tick += gcnew EventHandler(this,&MainForm::onCalculationProgress);
    FormClosing += gcnew FormClosingEventHandler(this,&MainForm::onClose);
    refreshCatalog();
    refreshScenario();
    updateModeControls();
}

MainForm::~MainForm() {
    if (playbackTimer != nullptr) delete playbackTimer;
    if (progressTimer != nullptr) delete progressTimer;
    if (worker != nullptr) delete worker;
    delete calculationState;
    delete repairPlan;
    delete scenarioGraph;
    delete departmentIds;
}

String^ MainForm::departmentName(int node) {
    return gcnew String(department(departmentIds->at(node)).name);
}

String^ MainForm::formatWeight(double value) {
    // Presentation only: store and edit the original round-trip doubles.
    if (!std::isfinite(value)) return L"—";
    double magnitude = std::abs(value);
    return value.ToString(magnitude != 0 && (magnitude < 0.01 || magnitude >= 1e9)
        ? L"0.###E+0" : L"0.########",CultureInfo::InvariantCulture);
}

String^ MainForm::metricUnit() {
    return (gcnew array<String^>{L" km",L" min",L" S/"})[metric->SelectedIndex];
}

Metrica MainForm::currentMetric() {
    return static_cast<Metrica>(metric->SelectedIndex);
}

String^ MainForm::routeText(const std::vector<int>& route) {
    auto names = gcnew array<String^>(static_cast<int>(route.size()));
    for (int i = 0; i < names->Length; ++i) names[i] = departmentName(route[i]);
    return String::Join(L" → ",names);
}

array<int>^ MainForm::routeArray(const std::vector<int>& route) {
    auto result = gcnew array<int>(static_cast<int>(route.size()));
    for (int i = 0; i < result->Length; ++i) result[i] = route[i];
    return result;
}

bool MainForm::scenarioAvailable() {
    return scenarioGraph != nullptr && worker != nullptr && !worker->IsBusy;
}

void MainForm::inspectNode(int node) {
    if (!scenarioAvailable() || node < 0 || node >= static_cast<int>(departmentIds->size())) return;
    const auto& item = department(departmentIds->at(node));
    status->Text = departmentName(node) + L" · Capital: " + gcnew String(item.capital);
}

void MainForm::inspectResultPair(int a, int b) {
    if (!scenarioAvailable() || a == b) return;
    auto edge = scenarioGraph->getConexion(a,b);
    status->Text = departmentName(a) + L" — " + departmentName(b) + (edge.existe
        ? L": " + formatWeight(edge.distancia) + L" km · " + formatWeight(edge.tiempo) + L" min · " + formatWeight(edge.costo) + L" S/"
        : gcnew String(L": Conexión faltante"));
}

void MainForm::onTabChanged(Object^, EventArgs^) {
    if (playbackTimer != nullptr && tabs->SelectedTab != resultsTab && playing) onPause(nullptr,nullptr);
}

void MainForm::onClose(Object^, FormClosingEventArgs^ e) {
    if (worker->IsBusy) {
        closing = true;
        e->Cancel = true;
        onCancel(nullptr,nullptr);
    } else if (!confirmDiscard()) {
        e->Cancel = true;
    }
}
}
