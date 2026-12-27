#include "MainForm.h"

namespace MathOsSky {
void MainForm::buildResults() {
    resultsScroll = gcnew Panel();
    resultsScroll->Dock = System::Windows::Forms::DockStyle::Fill;
    resultsScroll->AutoScroll = true;
    resultsScroll->BackColor = bg;
    resultsTab->Controls->Add(resultsScroll);
    resultsLayout = makeTable(1,3);
    resultsLayout->Dock = System::Windows::Forms::DockStyle::None;
    resultsScroll->Controls->Add(resultsLayout);
    resultsLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,80));
    resultsLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,66));
    resultsLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,34));
    auto header = makeTable(2,1);
    header->BackColor = System::Drawing::Color::White;
    header->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100));
    header->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Absolute,125));
    summary = makeHeading(L"Sin resultados. Calcula un recorrido.");
    summary->AutoSize = false;
    summary->Dock = System::Windows::Forms::DockStyle::Fill;
    optimalRouteButton = makeButton(L"Ver óptimo",gcnew EventHandler(this,&MainForm::onOptimal));
    header->Controls->Add(summary,0,0);
    header->Controls->Add(optimalRouteButton,1,0);
    resultsLayout->Controls->Add(header,0,0);
    resultUpper = makeTable(2,1);
    resultUpper->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,52));
    resultUpper->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,48));
    resultUpper->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
    resultsLayout->Controls->Add(resultUpper,0,1);
    resultGraph = gcnew GraphView();
    resultGraph->Dock = System::Windows::Forms::DockStyle::Fill;
    resultGraph->NodeSelected += gcnew Action<int>(this,&MainForm::inspectNode);
    resultGraph->PairSelected += gcnew Action<int,int>(this,&MainForm::inspectResultPair);
    graphCard = makeTable(1,2);
    graphCard->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,154));
    graphCard->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
    graphCard->Controls->Add(resultGraph,0,1);
    resultUpper->Controls->Add(graphCard,0,0);
    detailTabs = gcnew TabControl();
    detailTabs->Dock = System::Windows::Forms::DockStyle::Fill;
    itineraryTab = gcnew TabPage(L"Itinerario");
    repairTab = gcnew TabPage(L"Diagnóstico");
    detailTabs->TabPages->AddRange(gcnew array<TabPage^>{itineraryTab,repairTab});
    resultUpper->Controls->Add(detailTabs,1,0);
    buildResultDetails();
    buildPlaybackControls();
    buildCandidateTable();
    for each (DataGridView^ control in gcnew array<DataGridView^>{candidateGrid,connectionGrid,repairGrid,matrixGrid})
        control->KeyDown += gcnew KeyEventHandler(this,&MainForm::onGridKey);
}

void MainForm::buildResultDetails() {
    auto layout = makeTable(1,2);
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,108));
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
    itineraryTab->Controls->Add(layout);
    routeInfo = gcnew TextBox();
    routeInfo->Multiline = true;
    routeInfo->ReadOnly = true;
    routeInfo->WordWrap = true;
    routeInfo->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
    routeInfo->BackColor = System::Drawing::Color::White;
    routeInfo->Dock = System::Windows::Forms::DockStyle::Fill;
    routeInfo->Text = L"Selecciona una candidata o el óptimo";
    layout->Controls->Add(routeInfo,0,0);
    itineraryGrid = makeGrid();
    addColumn(itineraryGrid,L"step",L"Tramo",50,45);
    addColumn(itineraryGrid,L"from",L"Origen",85,100);
    addColumn(itineraryGrid,L"to",L"Destino",85,100);
    addColumn(itineraryGrid,L"weight",L"Peso",90,95);
    addColumn(itineraryGrid,L"total",L"Acumulado",90,95);
    layout->Controls->Add(itineraryGrid,0,1);
    auto repairLayout = makeTable(1,4);
    repairLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,70));
    repairLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,24));
    repairLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,42));
    repairLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
    repairTab->Controls->Add(repairLayout);
    repairInfo = makeLabel(L"Diagnóstico: sin cálculo");
    repairInfo->AutoSize = false;
    repairInfo->Dock = System::Windows::Forms::DockStyle::Fill;
    repairLayout->Controls->Add(repairInfo,0,0);
    repairProgress = gcnew ProgressBar();
    repairProgress->Dock = System::Windows::Forms::DockStyle::Fill;
    repairProgress->AccessibleName = L"Progreso del plan de corrección";
    repairLayout->Controls->Add(repairProgress,0,1);
    repairCalculate = makeButton(L"Actualizar recomendaciones",gcnew EventHandler(this,&MainForm::onCalculate));
    stylePrimary(repairCalculate);
    repairCalculate->Enabled = false;
    repairLayout->Controls->Add(repairCalculate,0,2);
    repairGrid = makeGrid();
    addColumn(repairGrid,L"a",L"Conexión faltante",100,100);
    addColumn(repairGrid,L"b",L"Destino",100,100);
    addColumn(repairGrid,L"s",L"Estado",90,80);
    repairGrid->CellClick += gcnew DataGridViewCellEventHandler(this,&MainForm::onMissingRow);
    repairLayout->Controls->Add(repairGrid,0,3);
}

void MainForm::buildPlaybackControls() {
    playbackLayout = makeTable(1,3);
    auto layout = playbackLayout;
    layout->BackColor = System::Drawing::Color::White;
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,42));
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,28));
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
    graphCard->Controls->Add(layout,0,0);
    playbackActions = makeFlow(false);
    playbackActions->Padding = System::Windows::Forms::Padding(0);
    playButton = makeButton(L"▶ Reproducir",gcnew EventHandler(this,&MainForm::onPlay));
    stylePrimary(playButton);
    pauseButton = makeButton(L"Pausar",gcnew EventHandler(this,&MainForm::onPause));
    resetPlaybackButton = makeButton(L"Reiniciar",gcnew EventHandler(this,&MainForm::onReset));
    nextLegButton = makeButton(L"Siguiente tramo",gcnew EventHandler(this,&MainForm::onAdvance));
    speed = makeCombo(gcnew array<String^>{L"0.5×",L"1×",L"2×"});
    speed->Width = 75;
    speed->SelectedIndex = 1;
    speed->AccessibleName = L"Velocidad de reproducción";
    speed->SelectedIndexChanged += gcnew EventHandler(this,&MainForm::onSpeed);
    for each (Control^ control in gcnew array<Control^>{playButton,pauseButton,resetPlaybackButton,nextLegButton,speed})
        playbackActions->Controls->Add(control);
    layout->Controls->Add(playbackActions,0,0);
    playbackProgress = gcnew ProgressBar();
    playbackProgress->Maximum = 1000;
    playbackProgress->Dock = System::Windows::Forms::DockStyle::Fill;
    playbackProgress->AccessibleName = L"Progreso de la reproducción";
    layout->Controls->Add(playbackProgress,0,1);
    playInfo = makeLabel(L"Selecciona una ruta · 1,1 s visuales por tramo a 1×");
    playInfo->AutoSize = false;
    playInfo->Dock = System::Windows::Forms::DockStyle::Fill;
    layout->Controls->Add(playInfo,0,2);
}

void MainForm::buildCandidateTable() {
    auto layout = makeTable(1,2);
    layout->BackColor = System::Drawing::Color::White;
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,44));
    layout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
    resultsLayout->Controls->Add(layout,0,2);
    auto controls = makeFlow(false);
    controls->Padding = System::Windows::Forms::Padding(0);
    previousPageButton = makeButton(L"Anterior",gcnew EventHandler(this,&MainForm::onPrev));
    nextPageButton = makeButton(L"Siguiente",gcnew EventHandler(this,&MainForm::onNext));
    pageNumber = makeNumber(1,1,1);
    pageNumber->ValueChanged += gcnew EventHandler(this,&MainForm::onPage);
    pageInfo = makeLabel(L"Sin candidatas");
    for each (Control^ control in gcnew array<Control^>{previousPageButton,nextPageButton,pageNumber,pageInfo}) controls->Controls->Add(control);
    layout->Controls->Add(controls,0,0);
    candidateGrid = makeGrid();
    addColumn(candidateGrid,L"number",L"#",62,50);
    addColumn(candidateGrid,L"route",L"Ruta",200,380);
    addColumn(candidateGrid,L"state",L"Estado",80,80);
    addColumn(candidateGrid,L"total",L"Total",110,100);
    addColumn(candidateGrid,L"best",L"Mejor parcial",110,100);
    candidateGrid->CellClick += gcnew DataGridViewCellEventHandler(this,&MainForm::onCandidate);
    layout->Controls->Add(candidateGrid,0,1);
}
}
