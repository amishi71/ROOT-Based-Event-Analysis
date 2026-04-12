// analyze_dimuon.C
// Purpose: Read dimuon TTree, apply cuts, plot invariant mass, fit Z peak.
// Stage 2 of pipeline: TTree -> histogram -> fit -> figures + output
//
// EXPLICIT ASSUMPTIONS:
//   - Input TTree produced by load_data.C (dimuon_data.root)
//   - Opposite-sign cut: require Q1 + Q2 = 0 (mu+ mu- pairs only)
//   - Z peak fit uses Gaussian (approximation — true lineshape is Breit-Wigner)
//   - Fit range [70, 110] GeV captures Z peak, avoids low-mass background
//   - We recompute M from 4-vectors as a cross-check of CMS pre-computed column

void analyze_dimuon()
{
    const char *OUTPUT_DIR = "../output/";
    const char *FIGURES_DIR = "../figures/";
    const double Z_MASS_PDG = 91.2;
    const double FIT_RANGE_LOW = 70.0;
    const double FIT_RANGE_HIGH = 110.0;
    const int NBINS = 50;
    const double HIST_LOW = 2.0;
    const double HIST_HIGH = 110.0;

    std::cout << "=== Stage 2: Dimuon Analysis ===" << std::endl;

    // ── Open TTree ────────────────────────────────────────────────────────────
    TString inpath = TString(OUTPUT_DIR) + "dimuon_data.root";
    TFile *f = TFile::Open(inpath);
    if (!f || f->IsZombie())
    {
        std::cerr << "ERROR: Cannot open " << inpath << std::endl;
        std::cerr << "       Run load_data.C first." << std::endl;
        return;
    }

    TTree *tree = (TTree *)f->Get("dimuon");
    if (!tree)
    {
        std::cerr << "ERROR: TTree 'dimuon' not found." << std::endl;
        return;
    }

    std::cout << "Total events in TTree: " << tree->GetEntries() << std::endl;

    // ── Create histograms ─────────────────────────────────────────────────────
    TH1F *h_cms = new TH1F("h_cms",
                           "Dimuon Invariant Mass (CMS);M [GeV];Events / bin",
                           NBINS, HIST_LOW, HIST_HIGH);

    TH1F *h_computed = new TH1F("h_computed",
                                "Dimuon Invariant Mass (Recomputed);M [GeV];Events / bin",
                                NBINS, HIST_LOW, HIST_HIGH);

    // ── Fill using TTree::Draw with opposite-sign cut ─────────────────────────
    // Cut assumption: Z->mu+mu- requires opposite charges (Q1+Q2==0)
    tree->Draw("M>>h_cms", "Q1+Q2==0", "goff");
    tree->Draw("sqrt((E1+E2)*(E1+E2)-(px1+px2)*(px1+px2)-(py1+py2)*(py1+py2)-(pz1+pz2)*(pz1+pz2))>>h_computed",
               "Q1+Q2==0 && (E1+E2)*(E1+E2)-(px1+px2)*(px1+px2)-(py1+py2)*(py1+py2)-(pz1+pz2)*(pz1+pz2)>0",
               "goff");

    Long64_t n_passed = h_cms->GetEntries();
    Long64_t n_removed = tree->GetEntries() - n_passed;
    std::cout << "Events passing opposite-sign cut: " << n_passed << std::endl;
    std::cout << "Events removed (same-sign):       " << n_removed << std::endl;

    // ── Cross-check: compare CMS M vs recomputed M ───────────────────────────
    // If distributions agree, our 4-vector computation is correct
    double cms_mean = h_cms->GetMean();
    double comp_mean = h_computed->GetMean();
    std::cout << "Mean M (CMS column):   " << cms_mean << " GeV" << std::endl;
    std::cout << "Mean M (recomputed):   " << comp_mean << " GeV" << std::endl;
    std::cout << "Difference:            " << TMath::Abs(cms_mean - comp_mean)
              << " GeV" << std::endl;

    // ── Fit Z peak ────────────────────────────────────────────────────────────
    // ASSUMPTION: Gaussian is an approximation of the Z lineshape
    std::cout << "\nFitting Z peak [" << FIT_RANGE_LOW
              << ", " << FIT_RANGE_HIGH << "] GeV..." << std::endl;

    h_cms->Fit("gaus", "Q", "", FIT_RANGE_LOW, FIT_RANGE_HIGH);
    TF1 *fit = h_cms->GetFunction("gaus");

    std::cout << "Fit mean  (Z mass):  "
              << fit->GetParameter(1) << " +/- " << fit->GetParError(1)
              << " GeV" << std::endl;
    std::cout << "Fit sigma (Z width): "
              << fit->GetParameter(2) << " +/- " << fit->GetParError(2)
              << " GeV" << std::endl;
    std::cout << "Chi2/NDF:            "
              << fit->GetChisquare() / fit->GetNDF() << std::endl;
    std::cout << "PDG Z mass:          " << Z_MASS_PDG << " GeV" << std::endl;

    // ── Draw and save figure ──────────────────────────────────────────────────
    h_cms->SetLineColor(kBlue + 1);
    h_cms->SetLineWidth(2);
    h_cms->SetStats(0);
    fit->SetLineColor(kRed);
    fit->SetLineWidth(2);

    // Define legend and reference line (used in both plots)
    TLegend *leg = new TLegend(0.55, 0.65, 0.88, 0.88);
    leg->AddEntry(h_cms, "CMS Data (MuRun2010B)", "l");
    leg->AddEntry(fit, "Gaussian fit", "l");

    // ── Plot 1: Full spectrum, log scale ─────────────────────────────────────
    TCanvas *c1 = new TCanvas("c1", "Dimuon Invariant Mass - Full", 900, 650);
    c1->SetLogy();
    h_cms->GetXaxis()->SetRangeUser(2, 110);
    h_cms->SetTitle("Dimuon Invariant Mass (CMS);M [GeV];Events / bin");
    h_cms->Draw("E");
    fit->Draw("SAME");
    TLine *zline1 = new TLine(Z_MASS_PDG, 0.5, Z_MASS_PDG, h_cms->GetMaximum());
    zline1->SetLineColor(kGreen + 2);
    zline1->SetLineStyle(2);
    zline1->SetLineWidth(2);
    zline1->Draw();
    leg->AddEntry(zline1, TString::Format("PDG Z mass = %.1f GeV", Z_MASS_PDG), "l");
    leg->Draw();
    c1->SaveAs(TString(FIGURES_DIR) + "dimuon_full_spectrum.png");

    // ── Plot 2: Z peak region, linear scale ──────────────────────────────────
    TCanvas *c2 = new TCanvas("c2", "Dimuon Z Peak", 900, 650);
    h_cms->GetXaxis()->SetRangeUser(60, 120);
    h_cms->SetTitle("Dimuon Invariant Mass: Z Peak Region (CMS);M [GeV];Events / bin");
    h_cms->Draw("E");
    fit->Draw("SAME");
    TLine *zline2 = new TLine(Z_MASS_PDG, 0, Z_MASS_PDG, h_cms->GetMaximum());
    zline2->SetLineColor(kGreen + 2);
    zline2->SetLineStyle(2);
    zline2->SetLineWidth(2);
    zline2->Draw();
    leg->Draw();
    c2->SaveAs(TString(FIGURES_DIR) + "dimuon_z_peak.png");

    std::cout << "Figures saved: dimuon_full_spectrum.png, dimuon_z_peak.png" << std::endl;

    // ── Save histograms ───────────────────────────────────────────────────────
    TDatime now;
    TString outpath = TString::Format("%sdimuon_analysis_%d.root",
                                      OUTPUT_DIR, now.GetDate());
    TFile *fout = new TFile(outpath, "RECREATE");
    h_cms->Write();
    h_computed->Write();
    fout->Close();
    f->Close();

    std::cout << "ROOT output: " << outpath << std::endl;
    std::cout << "=== Stage 2 complete ===" << std::endl;
}