# Typed Probabilistic Hyperedge-Replacement Graph Grammars

Status: **draft** (2026-12-02). Module `syntaxis::typed_hrg` (ADR 0202 Tier 1).

## 1. Concepts

A typed probabilistic hyperedge-replacement graph grammar (TP-HRG) models
heterogeneous spatial networks whose vertices belong to a four-level rooted
taxonomy (`TypeLattice`: Level 0 root, Level 1 functional families, Level 2
mesoscale subtypes, Level 3 fine typological variants) and whose edges carry
typed relational kinds (`EdgeKind`). Hierarchical decomposition builds a
bounded-interface derivation tree via balanced cut / Koenig minimum vertex
separators, inducing canonical boundary-typed context-free hyperedge-replacement
productions with exact Chi and Geman (1998) maximum-likelihood probabilities.

Six analytical families characterize the grammar and its derivation process:
grammatical information theory (Shannon, conditional, and branching-process
entropies, KL divergence from a type- and degree-matched configuration-model
null, MDL compression, and prequential cross-city codelength), syntax-tree
geometry (Song-Havlin-Makse box-covering fractal dimension, Horton-Strahler
bifurcation ratio, normalized Sackin and Colless imbalance), rule-spectrum and
urban resilience motifs (Zipf slope, cross-type triads, positive Forman-Ricci
bridges, 2-edge-connected lifeline redundancy, rank-1 dendritic cuts),
cross-level ontological entropy, derivation-step resilience trajectories
(Newman-Ziff percolation, Buldyrev two-layer GMCC, adaptive Schneider R-index,
normalized Laplacian Fiedler algebraic connectivity, lifeline reachability
under shock), and resilience-constrained procedural generation with causal
grammar-rule ablation gated by the Neutrality Declaration Section 3.6
Care-Ethics Firewall.

## 2. Content

- `typed_hrg.hpp`: `PurposeMode`, `AdmittedUrbanPurposeGuard`,
  `evaluate_urban_grammar_firewall`, `has_prohibited_attribute_name`;
  `Level1Family`, `EdgeKind`, `NodeType`, `TypeLattice`, `NodeAttributes`,
  `TypedNode`, `TypedEdge`, `TypedGraph`; `edge_forman_ricci`,
  `mean_forman_ricci`, `algebraic_connectivity_l2`, `schneider_r_targeted`,
  `schneider_r_random`, `percolation_thresholds`, `gmcc_survival`,
  `lifeline_reachability_under_shock`; `Nonterminal`, `HRGRule`, `TypedHRG`,
  `DerivationTree`, `TypedHRGResult`, `induce_typed_hrg`, `replay_derivation`,
  `prequential_codelength`; `DerivationFeatureVector`,
  `extract_derivation_features`; `ProceduralOptions`, `ProceduralResult`,
  `ablate_grammar_bridges`, `sample_resilient_city`,
  `run_causal_rule_ablation`.

## 3. Checks

`tests/check_typed_hrg.cpp` verifies taxonomy coarsening, exact analytic
benchmarks (Forman-Ricci curvature, normalized Fiedler eigenvalues on K_n,
C_n, P_n, K_{3,3}, Horton-Strahler R_B = 2.0 on complete binary trees),
lossless round-trip derivation replay across heterogeneous urban archetypes,
structural and resilience contrasts between woven and dendritic fabrics,
Chi-Geman probability normalization and prequential cross-city transfer,
causal rule ablation and constructive proceduralism, bit-exact determinism,
and Section 3.6 Care-Ethics Firewall enforcement.

## 4. Dependencies

`syntaxis::graphs`, `calx::random`.

## 5. References

Drewes, Kreowski, and Habel (1997); Chi and Geman (1998), *Comput. Linguist.*
24(2); Newman and Ziff (2000), *Phys. Rev. Lett.* 85; Song, Havlin, and Makse
(2005), *Nature* 433; Buldyrev et al. (2010), *Nature* 464; Schneider et al.
(2011), *PNAS* 108(10); Aguinaga et al. (2018), *IEEE TKDE* 30(11); Samal et
al. (2018), *Sci. Rep.* 8.
