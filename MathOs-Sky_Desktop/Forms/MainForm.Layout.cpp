#include "MainForm.h"

namespace MathOsSky {
Label^ MainForm::makeLabel(String^ text) {
    auto control = gcnew Label();
    control->Text = text;
    control->AutoSize = true;
    control->Margin = System::Windows::Forms::Padding(5, 5, 5, 3);
    control->ForeColor = navy;
    return control;
}

Button^ MainForm::makeButton(String^ text, EventHandler^ handler) {
    auto control = gcnew Button();
    control->Text = text;
    control->AutoSize = true;
    control->MinimumSize = System::Drawing::Size(76, 30);
    control->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
    control->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(216,226,238);
    control->BackColor = System::Drawing::Color::White;
    control->ForeColor = navy;
    control->Click += handler;
    return control;
}

ComboBox^ MainForm::makeCombo(array<String^>^ items) {
    auto control = gcnew ComboBox();
    control->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
    control->Width = 230;
    if (items != nullptr) control->Items->AddRange(items);
    if (control->Items->Count) control->SelectedIndex = 0;
    return control;
}

NumericUpDown^ MainForm::makeNumber(int low, int high, int value) {
    auto control = gcnew NumericUpDown();
    control->Minimum = Decimal(low);
    control->Maximum = Decimal(high);
    control->Value = Decimal(value);
    control->Width = 125;
    return control;
}

FlowLayoutPanel^ MainForm::makeFlow(bool vertical) {
    auto panel = gcnew FlowLayoutPanel();
    panel->AutoScroll = true;
    panel->Dock = System::Windows::Forms::DockStyle::Fill;
    panel->Padding = System::Windows::Forms::Padding(6);
    panel->FlowDirection = vertical ? System::Windows::Forms::FlowDirection::TopDown :
        System::Windows::Forms::FlowDirection::LeftToRight;
    panel->WrapContents = !vertical;
    return panel;
}

TableLayoutPanel^ MainForm::makeTable(int columns, int rows) {
    auto panel = gcnew TableLayoutPanel();
    panel->Dock = System::Windows::Forms::DockStyle::Fill;
    panel->ColumnCount = columns;
    panel->RowCount = rows;
    panel->Margin = System::Windows::Forms::Padding(0);
    return panel;
}

Label^ MainForm::makeHeading(String^ text) {
    auto control = makeLabel(text);
    control->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold);
    return control;
}

void MainForm::stylePrimary(Button^ control) {
    control->BackColor = blue;
    control->ForeColor = System::Drawing::Color::White;
    control->FlatAppearance->BorderColor = blue;
}

DataGridView^ MainForm::makeGrid() {
    auto control = gcnew DataGridView();
    control->Dock = System::Windows::Forms::DockStyle::Fill;
    control->ReadOnly = true;
    control->AllowUserToAddRows = false;
    control->AllowUserToDeleteRows = false;
    control->AllowUserToResizeRows = false;
    control->RowHeadersVisible = false;
    control->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
    control->MultiSelect = false;
    control->BackgroundColor = System::Drawing::Color::White;
    control->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
    control->GridColor = System::Drawing::Color::FromArgb(216,226,238);
    control->EnableHeadersVisualStyles = false;
    control->ColumnHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(232,239,249);
    control->ColumnHeadersDefaultCellStyle->ForeColor = navy;
    control->ColumnHeadersDefaultCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
    control->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
    control->DefaultCellStyle->ForeColor = navy;
    control->DefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(221,234,255);
    control->DefaultCellStyle->SelectionForeColor = navy;
    control->DefaultCellStyle->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
    control->AlternatingRowsDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(249,251,254);
    control->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
    control->AutoSizeRowsMode = System::Windows::Forms::DataGridViewAutoSizeRowsMode::DisplayedCells;
    return control;
}

void MainForm::addColumn(DataGridView^ target, String^ key, String^ text, int minimum, float share) {
    auto column = gcnew DataGridViewTextBoxColumn();
    column->Name = key;
    column->HeaderText = text;
    column->MinimumWidth = minimum;
    column->FillWeight = share;
    // The row index represents a graph vertex in the matrices; never reorder rows.
    column->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
    target->Columns->Add(column);
}

void MainForm::buildInterface() {
    Text = L"MathOs-Sky | Perú · Explora y conecta";
    Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
    this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
    this->AutoScaleDimensions = System::Drawing::SizeF(96.0f,96.0f);
    MinimumSize = System::Drawing::Size(800,600);
    ClientSize = System::Drawing::Size(1280,820);
    BackColor = bg;
    ForeColor = navy;
    auto root = makeTable(1,3);
    root->AutoSize = false;
    root->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100.0f));
    // Logical pixels at 96 DPI; WinForms scales these absolute styles with the form.
    root->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,88.0f));
    root->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100.0f));
    root->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,54.0f));
    Controls->Add(root);

    auto header = makeTable(2,1);
    header->AutoSize = false;
    header->Padding = System::Windows::Forms::Padding(8);
    header->BackColor = System::Drawing::Color::White;
    header->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Absolute,64.0f));
    header->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100.0f));
    header->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100.0f));
    auto mark = makeLabel(L"↗");
    mark->AutoSize = false;
    mark->Font = gcnew System::Drawing::Font(L"Segoe UI",24,System::Drawing::FontStyle::Bold);
    mark->BackColor = navy;
    mark->ForeColor = System::Drawing::Color::White;
    mark->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
    mark->Dock = System::Windows::Forms::DockStyle::None;
    mark->Anchor = System::Windows::Forms::AnchorStyles::None;
    mark->Size = System::Drawing::Size(52,52);
    mark->Margin = System::Windows::Forms::Padding(0);
    header->Controls->Add(mark,0,0);

    // Explicit text rows with equal flexible space above and below the brand.
    auto brand = makeTable(1,4);
    brand->AutoSize = false;
    brand->Padding = System::Windows::Forms::Padding(4,0,0,0);
    brand->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100.0f));
    brand->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,50.0f));
    brand->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,36.0f));
    brand->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,24.0f));
    brand->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,50.0f));
    auto title = makeLabel(L"MathOs-Sky");
    title->AutoSize = false;
    title->Font = gcnew System::Drawing::Font(L"Segoe UI",17,System::Drawing::FontStyle::Bold);
    title->Dock = System::Windows::Forms::DockStyle::Fill;
    title->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
    title->Margin = System::Windows::Forms::Padding(0);
    auto tagline = makeLabel(L"PERÚ · EXPLORA Y CONECTA");
    tagline->AutoSize = false;
    tagline->Font = gcnew System::Drawing::Font(L"Segoe UI",8.5f,System::Drawing::FontStyle::Bold);
    tagline->ForeColor = System::Drawing::Color::FromArgb(82,97,117);
    tagline->Dock = System::Windows::Forms::DockStyle::Fill;
    tagline->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
    tagline->Margin = System::Windows::Forms::Padding(0);
    brand->Controls->Add(title,0,1);
    brand->Controls->Add(tagline,0,2);
    header->Controls->Add(brand,1,0);
    root->Controls->Add(header,0,0);

    tabs = gcnew TabControl();
    tabs->Dock = System::Windows::Forms::DockStyle::Fill;
    plannerTab = gcnew TabPage(L"Planificar");
    matrixTab = gcnew TabPage(L"Matrices");
    resultsTab = gcnew TabPage(L"Mi recorrido / Explorar");
    auto modelTab = gcnew TabPage(L"Datos y modelo");
    tabs->TabPages->AddRange(gcnew array<TabPage^>{plannerTab,matrixTab,resultsTab,modelTab});
    root->Controls->Add(tabs,0,1);
    buildPlanner();
    buildMatrices();
    buildResults();
    buildModel(modelTab);
    tabs->SelectedIndexChanged += gcnew EventHandler(this,&MainForm::onTabChanged);

    auto footer = makeTable(3,1);
    footer->BackColor = System::Drawing::Color::White;
    footer->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100));
    footer->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Absolute,145));
    footer->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Absolute,100));
    status = makeLabel(L"Crea un escenario.");
    status->AutoSize = false;
    status->Dock = System::Windows::Forms::DockStyle::Fill;
    status->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
    progress = gcnew ProgressBar();
    progress->Dock = System::Windows::Forms::DockStyle::Fill;
    progress->Visible = false;
    cancelCalculationButton = makeButton(L"Cancelar",gcnew EventHandler(this,&MainForm::onCancel));
    cancelCalculationButton->Enabled = false;
    footer->Controls->Add(status,0,0);
    footer->Controls->Add(progress,1,0);
    footer->Controls->Add(cancelCalculationButton,2,0);
    root->Controls->Add(footer,0,2);
    plannerScroll->Resize += gcnew EventHandler(this,&MainForm::fitLayouts);
    resultsScroll->Resize += gcnew EventHandler(this,&MainForm::fitLayouts);
    fitLayouts(nullptr,nullptr);
}

void MainForm::buildModel(TabPage^ tab) {
    auto model = makeFlow(true);
    tab->Controls->Add(model);
    model->Controls->Add(makeHeading(L"Datos y estimaciones"));
    explanation = makeLabel(L"Crea un escenario para ver sus cantidades.");
    explanation->MaximumSize = System::Drawing::Size(680,0);
    model->Controls->Add(explanation);
    for each (String^ line in gcnew array<String^>{
        L"Catálogo: 24 departamentos y capitales. INEI, Directorio Nacional de Municipalidades 2019.",
        L"Distancia: Haversine, radio terrestre = 6371 km.",
        L"Movimiento (min): 60 × [min(d, 200)/300 + max(0, d − 200)/650].",
        L"Tiempo (min): 30 + movimiento. Costo (S/): 20 + 0.15 × d + 0.30 × movimiento.",
        L"Grafo no dirigido; no representa conexiones aéreas, tarifas ni servicios comerciales.",
        L"TSP: (n − 1)! / 2 ciclos canónicos, origen fijo, inversos eliminados, empate conserva la primera ruta.",
        L"Reproducción: 1,1 segundos visuales por tramo a 1×; no representan minutos de viaje.",
        L"Azul: tramo activo · Verde: recorrido · Línea discontinua ámbar: conexión faltante.",
        L"Grupo 05 · Matemática Computacional · UPC"}) {
        auto item = makeLabel(line);
        item->MaximumSize = System::Drawing::Size(680,0);
        model->Controls->Add(item);
    }
}

int MainForm::scaled(int logical) {
    return static_cast<int>(Math::Round(logical * this->DeviceDpi / 96.0));
}

void MainForm::fitLayouts(Object^,EventArgs^) {
    if (fitting || plannerScroll == nullptr || resultsScroll == nullptr) return;
    fitting = true;
    try {
        // Scroll rather than shrink the graph, editor or tables below usable bounds.
        int plannerWidth = Math::Max(scaled(450),plannerScroll->ClientSize.Width-SystemInformation::VerticalScrollBarWidth);
        bool stackPlanner = plannerWidth < scaled(735);
        if (stackPlanner != plannerStacked) {
            plannerLayout->SuspendLayout();
            plannerLayout->Controls->Remove(scenarioSettings);
            plannerLayout->Controls->Remove(plannerRight);
            plannerLayout->ColumnStyles->Clear();
            plannerLayout->RowStyles->Clear();
            plannerLayout->ColumnCount = stackPlanner ? 1 : 2;
            plannerLayout->RowCount = stackPlanner ? 2 : 1;
            if (stackPlanner) {
                plannerLayout->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100));
                plannerLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,static_cast<float>(scaled(740))));
                plannerLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
            } else {
                plannerLayout->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Absolute,static_cast<float>(scaled(270))));
                plannerLayout->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100));
                plannerLayout->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
            }
            plannerLayout->Controls->Add(scenarioSettings,0,0);
            plannerLayout->Controls->Add(plannerRight,stackPlanner?0:1,stackPlanner?1:0);
            plannerStacked = stackPlanner;
            plannerLayout->ResumeLayout();
        }
        if (!stackPlanner) plannerLayout->ColumnStyles[0]->Width = static_cast<float>(scaled(270));
        else plannerLayout->RowStyles[0]->Height = static_cast<float>(scaled(740));
        plannerRight->RowStyles[0]->Height = static_cast<float>(scaled(48));
        plannerRight->RowStyles[2]->Height = static_cast<float>(scaled(245));
        plannerLayout->Size = System::Drawing::Size(plannerWidth,
            Math::Max(plannerScroll->ClientSize.Height,scaled(stackPlanner?1740:1000)));

        int resultsWidth = Math::Max(scaled(450),resultsScroll->ClientSize.Width-SystemInformation::VerticalScrollBarWidth);
        bool stackResults = resultsWidth < scaled(1070);
        if (stackResults != resultsStacked) {
            resultUpper->SuspendLayout();
            resultUpper->Controls->Remove(graphCard);
            resultUpper->Controls->Remove(detailTabs);
            resultUpper->ColumnStyles->Clear();
            resultUpper->RowStyles->Clear();
            resultUpper->ColumnCount = stackResults?1:2;
            resultUpper->RowCount = stackResults?2:1;
            if (stackResults) {
                resultUpper->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,100));
                resultUpper->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Absolute,static_cast<float>(scaled(550))));
                resultUpper->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
            } else {
                resultUpper->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,52));
                resultUpper->ColumnStyles->Add(gcnew ColumnStyle(System::Windows::Forms::SizeType::Percent,48));
                resultUpper->RowStyles->Add(gcnew RowStyle(System::Windows::Forms::SizeType::Percent,100));
            }
            resultUpper->Controls->Add(graphCard,0,0);
            resultUpper->Controls->Add(detailTabs,stackResults?0:1,stackResults?1:0);
            resultsStacked = stackResults;
            resultUpper->ResumeLayout();
        }

        resultsLayout->RowStyles[0]->Height = static_cast<float>(scaled(resultsWidth < scaled(620) ? 115 : 80));
        int graphWidth = stackResults ? resultsWidth : static_cast<int>(resultsWidth*0.52);
        bool compactPlayback = graphWidth < scaled(620);
        playbackLayout->RowStyles[0]->Height = static_cast<float>(scaled(compactPlayback?76:42));
        graphCard->RowStyles[0]->Height = static_cast<float>(scaled(compactPlayback?154:110));
        if (stackResults) resultUpper->RowStyles[0]->Height = static_cast<float>(scaled(compactPlayback?570:530));
        resultsLayout->Size = System::Drawing::Size(resultsWidth,
            Math::Max(resultsScroll->ClientSize.Height,scaled(stackResults?1440:1020)));
    } finally {
        fitting = false;
    }
}
}
