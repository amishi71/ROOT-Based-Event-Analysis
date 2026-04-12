# Assumptions Log
## ROOT-Based Event Analysis
Last updated: 2026-04-12

---

## first_histogram.C

### Parameters

| Parameter     | Value  | Rationale                                    |
| ------------- | ------ | -------------------------------------------- |
| assumed_mean  | 5.0    | Arbitrary; center of [0,10] range            |
| assumed_sigma | 1.0    | Arbitrary; fits cleanly in range             |
| n_entries     | 1000   | Large enough for stable Gaussian fit         |
| random_seed   | 42     | Fixed for reproducibility                    |
| fit_range     | [2, 8] | ±3σ around mean — excludes tail fluctuations |

### Caveats
- Data assumed Gaussian (real data may not be)
- Mean and sigma have no physics motivation — demonstration only

### Verification (run 2026-03-27)

| Quantity  | Expected    | Actual          | Pass? |
| --------- | ----------- | --------------- | ----- |
| Fit mean  | 5.0 ± 0.032 | 4.99927 ± 0.032 | ✓     |
| Fit sigma | 1.0 ± ~0.02 | 0.99315 ± 0.024 | ✓     |
| Chi2/NDF  | ~1.0        | 0.736           | ✓     |

---

## CMS MuRun2010B Dimuon Analysis

### Environment
- ROOT version: 6.30.04 (conda-forge, root-env)
- Homebrew ROOT 6.38 NOT used — has Cling ABI bug on Apple Silicon (macosxarm64)
- Always activate before running: `conda activate root-env`
- Raw CMS data stored on external SSD, not in repo
- Data path: `/Volumes/HP P500/ROOT-Analysis-Data/`
- To reproduce: download MuRun2010B_0.csv from opendata.cern.ch/record/700

### Stage 0 — Data Preprocessing
- Raw CSV has 21 columns including Type1 and Type2 (muon type: G=global, T=tracker)
- Type1 and Type2 stripped using python3 to create MuRun2010B_clean.csv
- Columns kept: Run, Event, E1, px1, py1, pz1, pt1, eta1, phi1, Q1, E2, px2, py2, pz2, pt2, eta2, phi2, Q2, M
- Assumption: muon type (G/T) is not needed for invariant mass analysis

### Stage 1 — Data Loading (load_data.C)
- Input: MuRun2010B_clean.csv (10,000 events)
- TTree::ReadFile used instead of std::ifstream (avoids Cling bug on ROOT 6.38)
- Header row on line 1 skipped automatically by TTree::ReadFile
- All momentum and energy values are in GeV
- No event selection applied at this stage — raw data preserved in TTree
- Output: output/dimuon_data.root

### Stage 2 — Analysis (analyze_dimuon.C)

#### Opposite-Sign Cut
- Assumption: Z -> mu+mu- requires one positive and one negative muon
- Cut: require Q1 + Q2 == 0
- Effect: 6258/10000 events pass (3742 removed)
- Rationale: same-sign pairs cannot come from Z decay, only combinatorial background

#### Invariant Mass Cross-Check
- CMS pre-computed M column compared against our 4-vector computation
- Formula: M = sqrt((E1+E2)^2 - (px1+px2)^2 - (py1+py2)^2 - (pz1+pz2)^2)
- Result: means agree to 0.00121654 GeV — 4-vector computation verified correct
- Any discrepancy > 0.01 GeV flagged as warning

#### Z Peak Fit
- Fit function: Gaussian (approximation)
- True Z lineshape is Breit-Wigner convolved with detector resolution
- Gaussian sufficient to locate peak for this analysis
- Fit range: [70, 110] GeV — captures Z peak, avoids low-mass background
- Fit result: mean = 85.9 ± 5.9 GeV, sigma = 18.5 ± 12.0 GeV
- PDG Z mass: 91.2 GeV
- Offset from PDG expected: only one CSV file (10k events), Gaussian approximation
- Chi2/NDF: 0.503 (acceptable)

#### Output Versioning
- Output filename includes date: dimuon_analysis_YYYYMMDD.root
- Reruns on same day will overwrite — add timestamp if needed in future
- Two histograms saved: h_cms (CMS column) and h_computed (our 4-vector calculation)

### Known Limitations
- Only MuRun2010B_0.csv loaded (10k events) — full dataset has 5 files (~50k events)
- Gaussian fit is approximation of true Breit-Wigner Z lineshape
- No systematic uncertainty estimation yet 
- No pt or eta cuts applied beyond CMS pre-selection