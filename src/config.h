// config.h
// Central configuration for all analysis parameters.
// EVERY magic number in the analysis lives here.
// To change the analysis, change this file — not the analysis code.
//
// EXPLICIT ASSUMPTIONS:
//   - CMS data is from MuRun2010B (Run 2010, B stream)
//   - Invariant mass column "M" is pre-computed by CMS (we also verify it)
//   - Z boson expected at ~91.2 GeV (PDG value)
//   - Fit range chosen to capture Z peak and exclude low-mass region
//   - Opposite-sign cut: require Q1 != Q2 (muon + antimuon pairs only)

#ifndef CONFIG_H
#define CONFIG_H

// ── Input/Output paths ────────────────────────────────────────────────────────
const char *DATA_FILE = "/Volumes/HP P500/ROOT-Analysis-Data/MuRun2010B_0.csv";
const char *OUTPUT_DIR = "../output/";
const char *FIGURES_DIR = "../figures/";

// ── Physics parameters ────────────────────────────────────────────────────────
const double Z_MASS_PDG = 91.2;      // GeV, PDG 2022
const double FIT_RANGE_LOW = 70.0;   // GeV, lower bound for Z peak fit
const double FIT_RANGE_HIGH = 110.0; // GeV, upper bound for Z peak fit

// ── Histogram binning ─────────────────────────────────────────────────────────
const int NBINS = 100;
const double HIST_LOW = 2.0;    // GeV, minimum invariant mass in dataset
const double HIST_HIGH = 110.0; // GeV, maximum invariant mass in dataset

// ── Event selection cuts ──────────────────────────────────────────────────────
// Opposite-sign cut: only keep muon pairs with opposite charge
// Assumption: Z -> mu+mu- requires Q1 + Q2 = 0
const bool APPLY_OPPOSITE_SIGN_CUT = true;

#endif // CONFIG_H