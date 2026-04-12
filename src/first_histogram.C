// first_histogram.C
// note: this is a .C file, but it contains C++ code. ROOT uses .C files for its macros,
// which are written in C++. The code inside is C++ syntax, and ROOT's interpreter (Cling)
// can execute it as C++ code.
// Purpose: Generate fake Gaussian data, fill histogram, fit, save output
//
// EXPLICIT ASSUMPTIONS:
//   - Data is Gaussian-distributed (real data may not be)
//   - Mean = 5.0, Sigma = 1.0 (chosen arbitrarily for demonstration)
//   - N = 1000 entries
//   - Random seed = 42 (fixed for reproducibility)
//   - Fit range: [mean - 3*sigma, mean + 3*sigma] = [2.0, 8.0]

void first_histogram()
{
    const double assumed_mean = 5.0;
    const double assumed_sigma = 1.0;
    const int n_entries = 1000;
    const int random_seed = 42;

    gRandom->SetSeed(random_seed);

    TH1F *h = new TH1F("h1", "Gaussian Test;Value;Counts", 50, 0, 10);

    for (int i = 0; i < n_entries; i++)
    {
        h->Fill(gRandom->Gaus(assumed_mean, assumed_sigma));
    }

    h->Fit("gaus", "Q", "", assumed_mean - 3 * assumed_sigma, assumed_mean + 3 * assumed_sigma);

    TF1 *fit = h->GetFunction("gaus"); // declared ONCE here

    std::cout << "Fit mean:  " << fit->GetParameter(1)
              << " +/- " << fit->GetParError(1) << std::endl;
    std::cout << "Fit sigma: " << fit->GetParameter(2)
              << " +/- " << fit->GetParError(2) << std::endl;
    std::cout << "Chi2/NDF:  " << fit->GetChisquare() / fit->GetNDF() << std::endl;

    // Save figure BEFORE closing file (h must still be in memory)
    TCanvas *c = new TCanvas("c1", "First Histogram", 800, 600);
    h->SetStats(1);
    h->Draw();
    fit->Draw("SAME");
    c->SaveAs("../figures/first_histogram.png");
    TFile *f = new TFile("../output/first_histogram.root", "RECREATE");
    h->Write();
    f->Close();

    std::cout << "Done. Output saved to output/first_histogram.root" << std::endl;
}