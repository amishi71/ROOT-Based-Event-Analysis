# Cuts Log
## ROOT-Based Event Analysis — CMS MuRun2010B Dimuon Analysis
Last updated: 2026-04-12

---

## What is a cut?
A cut is a selection criterion applied to event data.
Events failing the cut are removed from the analysis.
Every cut must be documented with: what it is, why it was applied, and what effect it had.

---

## Cut 1 — CMS Pre-selection (applied by CMS, not us)

| Field       | Value                                                                                                                           |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------- |
| Applied by  | CMS (upstream, before we receive the data)                                                                                      |
| Description | Events selected requiring exactly two muons with invariant mass between 2-110 GeV, one of which is a high-quality "global" muon |
| Rationale   | Standard CMS Mu primary dataset selection                                                                                       |
| Effect      | Unknown — we receive already-filtered data                                                                                      |
| Reference   | opendata.cern.ch/record/700                                                                                                     |

**Assumption:** We trust the CMS pre-selection. We do not re-derive it.

---

## Cut 2 — Opposite-Sign Cut (applied in analyze_dimuon.C)

| Field             | Value                                                                                                                    |
| ----------------- | ------------------------------------------------------------------------------------------------------------------------ |
| Applied by        | analyze_dimuon.C, line: `Q1 + Q2 == 0`                                                                                   |
| Description       | Keep only muon pairs where Q1 and Q2 have opposite signs                                                                 |
| Rationale         | Z boson decays to mu+ mu- (opposite charges). Same-sign pairs cannot come from Z decay and are combinatorial background. |
| Events before cut | 10,000                                                                                                                   |
| Events after cut  | 6,258                                                                                                                    |
| Events removed    | 3,742 (37.4%)                                                                                                            |
| Effect on Z peak  | Improves signal-to-background ratio                                                                                      |

**Assumption:** All opposite-sign pairs are signal candidates.
This is an approximation — some opposite-sign pairs are also background
(e.g. from different parent particles). A full analysis would apply
additional cuts (pt, eta, isolation) to further purify the sample.

---

## Cuts Not Yet Applied (future work)

| Cut            | Reason not applied                  | Priority |
| -------------- | ----------------------------------- | -------- |
| pt > X GeV     | Would reduce low-pt background      | Medium   |
| abs(eta) < 2.4 | Muon detector acceptance            | Medium   |
| Isolation cut  | Remove muons from jets              | High     |
| Vertex cut     | Require both muons from same vertex | Medium   |

---

## Cut Flow Summary

| Stage                          | Events | Fraction kept |
| ------------------------------ | ------ | ------------- |
| Raw CSV                        | 10,000 | 100%          |
| After opposite-sign cut        | 6,258  | 62.6%         |
| After Z fit range [70,110] GeV | ~500   | ~5% of total  |