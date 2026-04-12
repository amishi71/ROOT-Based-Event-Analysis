// run_all.C
// Purpose: Run the complete analysis pipeline in the correct order.
// Usage (from src/ directory):  root -b -q run_all.C
//
// Pipeline:
//   Stage 1: load_data.C      — CSV -> TTree saved to output/
//   Stage 2: analyze_dimuon.C — TTree -> histogram -> fit -> figures + output
//
// EXPLICIT ASSUMPTIONS:
//   - Run from src/ directory
//   - CMS data at /Volumes/HP P500/ROOT-Analysis-Data/MuRun2010B_0.csv
//   - output/ and figures/ directories exist at project root

void run_all()
{
    std::cout << "========================================" << std::endl;
    std::cout << " ROOT-Based Event Analysis Pipeline     " << std::endl;
    std::cout << " CMS MuRun2010B Dimuon Analysis         " << std::endl;
    std::cout << "========================================" << std::endl;

    TDatime start;
    std::cout << "Run started: " << start.AsString() << std::endl;
    std::cout << std::endl;

    gROOT->ProcessLine(".x load_data.C");
    std::cout << std::endl;
    gROOT->ProcessLine(".x analyze_dimuon.C");

    std::cout << std::endl;
    TDatime end;
    std::cout << "Run finished: " << end.AsString() << std::endl;
    std::cout << "========================================" << std::endl;
}