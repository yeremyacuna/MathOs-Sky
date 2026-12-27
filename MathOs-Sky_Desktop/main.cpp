#include "Forms/MainForm.h"
#include "../tests/TestForm.h"
using namespace System;
using namespace System::Windows::Forms;
[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    if(args->Length==1 && args[0]==L"--test-form") Application::Run(gcnew MathOsSky::TestForm());
    else Application::Run(gcnew MathOsSky::MainForm());
    return 0;
}
