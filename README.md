# ROOT-Based Event Analysis: Reproducible Particle Physics

A demonstration of **reproducible scientific analysis** using CERN ROOT,
applied to real CMS collision data from the LHC.

Uses [CERN ROOT](https://root.cern) framework for histogramming and fitting.

---

## What This Does

Loads real CMS dimuon collision events (MuRun2010B), applies an opposite-sign
muon selection, computes the dimuon invariant mass, and fits the Z boson peak
at ~91 GeV.

**Claim tested:**
> Scientific analysis is meaningless if it cannot be rerun and audited.

---

## Quick Start

```bash
# 1. Clone the repo
git clone https://github.com/amishi71/ROOT-Based-Event-Analysis.git
cd ROOT-Based-Event-Analysis

# 2. Create and activate the environment
conda env create -f environment.yml
conda activate root-env

# 3. Download CMS open data
#    Go to: https://opendata.cern.ch/record/700
#    Download MuRun2010B_0.csv, then run:
python3 scripts/clean_csv.py --input /your/path/MuRun2010B_0.csv
#    This strips non-numeric columns and produces MuRun2010B_clean.csv
#    Then update DATA_FILE in src/load_data.C to point to the clean file



# 4. Strip non-numeric columns from CSV
python3 scripts/clean_csv.py

# 5. Run the full pipeline
cd src
root -b -q load_data.C
root -b -q analyze_dimuon.C
```

**Expected output:**
- `output/dimuon_data.root` — TTree with 10,000 events
- `output/dimuon_analysis_YYYYMMDD.root` — histograms
- `figures/dimuon_full_spectrum.png` — full mass spectrum
- `figures/dimuon_z_peak.png` — Z peak region

---

## Results

![Dimuon Invariant Mass](figures/dimuon_full_spectrum.png)

Z boson peak fit: **85.9 ± 5.9 GeV** (PDG value: 91.2 GeV)  
Offset expected — Gaussian approximation, single CSV file (10k events).

---

## Project Structure

```
ROOT-Based-Event-Analysis/
├── src/
│   ├── first_histogram.C     # Stage 0: fake data → histogram → fit
│   ├── load_data.C           # Stage 1: CMS CSV → ROOT TTree
│   ├── analyze_dimuon.C      # Stage 2: TTree → invariant mass → Z fit
│   ├── run_all.C             # Master pipeline script
│   └── config.h              # Centralized constants (not yet wired in)
├── audit/
│   ├── assumptions.md        # Every assumption documented explicitly
│   └── cuts_log.md           # Every selection cut with rationale and effect
├── figures/                  # Output plots
├── output/                   # ROOT output files (date-stamped)
├── notes/                    # Engineering notebook
├── environment.yml           # Pinned conda environment
└── README.md
```

---

## Reproducibility

- Environment pinned via `environment.yml` (ROOT 6.30.04, conda-forge)
- Random seed fixed in `first_histogram.C` (seed = 42)
- Output filenames are date-stamped (`dimuon_analysis_YYYYMMDD.root`)
- Assumptions logged in `audit/assumptions.md`
- Cuts logged in `audit/cuts_log.md`

**Note:** Homebrew ROOT 6.38 has a Cling ABI bug on Apple Silicon.
Use the conda environment provided.

**Known limitation:** `config.h` exists but is not yet `#include`d by the
analysis scripts — constants are currently duplicated inline. Wiring this up
is deferred to a later milestone.

---

## Data

CMS MuRun2010B dimuon dataset — real LHC collision data from 2010.  
Available at [opendata.cern.ch/record/700](https://opendata.cern.ch/record/700).

Raw data not included — too large for git.  
See `audit/assumptions.md` for data provenance.
