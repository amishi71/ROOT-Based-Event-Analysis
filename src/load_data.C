// load_data.C
// Purpose: Read CMS MuRun2010B CSV into a ROOT TTree and save to .root file.
// Stage 1 of pipeline: CSV on disk -> TTree on disk
//
// EXPLICIT ASSUMPTIONS:
//   - CSV columns: Run,Event,E1,px1,py1,pz1,pt1,eta1,phi1,Q1,
//                          E2,px2,py2,pz2,pt2,eta2,phi2,Q2,M
//   - First row is a header (handled by TTree::ReadFile automatically)
//   - All momentum/energy values are in GeV
//   - Uses TTree::ReadFile to avoid std::ifstream (Homebrew ROOT 6.38 bug)

void load_data()
{
    const char *DATA_FILE = "/Volumes/HP P500/ROOT-Analysis-Data/MuRun2010B_clean.csv";
    const char *OUTPUT_DIR = "../output/";

    std::cout << "=== Stage 1: Loading CMS data ===" << std::endl;
    std::cout << "Input: " << DATA_FILE << std::endl;

    // ── Create TTree and read CSV directly ────────────────────────────────────
    // TTree::ReadFile handles header, comma delimiter, and type inference
    TTree *tree = new TTree("dimuon", "CMS Dimuon Events MuRun2010B");

    Long64_t n_loaded = tree->ReadFile(
        DATA_FILE,
        "Run/I:Event/I:E1/D:px1/D:py1/D:pz1/D:pt1/D:eta1/D:phi1/D:Q1/I:"
        "E2/D:px2/D:py2/D:pz2/D:pt2/D:eta2/D:phi2/D:Q2/I:M/D",
        ',');

    if (n_loaded <= 0)
    {
        std::cerr << "ERROR: No events loaded. Check file path." << std::endl;
        return;
    }

    // ── Save to ROOT file ─────────────────────────────────────────────────────
    TString outpath = TString(OUTPUT_DIR) + "dimuon_data.root";
    TFile *f = new TFile(outpath, "RECREATE");
    tree->Write();
    f->Close();

    std::cout << "Events loaded: " << n_loaded << std::endl;
    std::cout << "Output saved:  " << outpath << std::endl;
    std::cout << "=== Stage 1 complete ===" << std::endl;
}