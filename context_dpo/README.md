# Typed Probabilistic Context-Sensitive Double-Pushout Graph Grammars

Status: **draft** (2026-12-02). Module `syntaxis::context_dpo` (ADR 0204 Tier 1).

## 1. Concepts

A typed probabilistic context-sensitive Double-Pushout (DPO) graph grammar
extends `syntaxis::typed_hrg` (ADR 0202) from context-free hyperedge
replacement to algebraic span rewriting `L <-l- K -r-> R` conditioned on the
live 1-hop and 2-hop ambient spatial-relational neighborhood `C(K; G_t)` and
guarded by formal Habel-Heckel-Taentzer (1996) Negative Application Conditions
(NACs).

Every production verifies Ehrig et al. (2006) pushout-complement gluing
conditions (Identification Condition and Dangling Condition) before executing
the two-pushout rewrite `G <- D -> H`. Progressive top-down replay constructs
a re-entrant Causal Derivation DAG `D = (V_D, E_tree U E_ctx)` recording both
hierarchical refinement edges and cross-branch context-coupling dependencies.
Exact counterfactual order-swap evaluation classifies non-ancestor derivation
step pairs into parallel-independent commuting steps and contextual critical
pairs, quantifying DAG re-entrancy, parallel independence, critical-pair
density, local diamond confluence, Song-Havlin-Makse DAG box-covering fractal
dimension, and antichain parallelism.

Hierarchical Dirichlet-smoothed contextual probabilities `P_CSG(r | X, c)`
quantify exact empirical conditional mutual information `I_emp(R; C | X)`,
Miller-Madow bias-corrected context gain `I_MM(R; C | X)`, and apples-to-apples
matched-ladder prequential cross-city bit savings against the context-free
baseline. Context-sensitive constructive procedural generation combines
real-time ambient context tilting with live structural NAC enforcement
(`NAC_CutBottleneck`, `NAC_MonoFunctionalEnclave`, `NAC_LifelineIsolation`)
gated by the Neutrality Declaration Section 3.6 Care-Ethics Firewall.

## 2. Content

- `context_dpo.hpp`: `AmbientContextSignature`, `AmbientNeighborhood`,
  `extract_ambient_neighborhood`, `extract_ambient_context`; `NacKind`,
  `NacSpec`, `NacPattern`, `NacEvaluation`, `nac_pattern_violated`,
  `evaluate_structural_nacs`; `DpoRule`, `DpoMatch`, `DpoGluingCheck`,
  `DpoApplyOptions`, `DpoStepReceipt`, `DpoApplyResult`,
  `make_dpo_rule_from_hrg`, `verify_dpo_gluing_condition`, `apply_dpo_step`,
  `are_dpo_steps_parallel_independent`; `CausalEdgeKind`, `CausalDagEdge`,
  `DpoDerivationStep`, `CausalDerivationDag`, `CriticalPairReport`,
  `ContextInfoStats`, `ContextCsgModel`, `ContextDpoOptions`,
  `ContextDpoResult`, `build_context_csg_model`, `analyze_critical_pairs`,
  `induce_context_dpo`, `replay_context_dpo_derivation`;
  `PrequentialComparison`, `prequential_csg_vs_cfg`; `CsgDerivationFeatures`,
  `extract_csg_features`; `l1_total_variation_distance`,
  `enclave_isolation_rate`, `ContextProceduralOptions`,
  `ContextProceduralResult`, `sample_context_dpo_city`,
  `FourWayCohortSummary`, `FourWayAblationReport`,
  `run_four_way_cfg_vs_csg_ablation`.

## 3. Checks

`tests/check_context_dpo.cpp` verifies Ehrig DPO Identification and Dangling
gluing conditions, algebraic and structural NAC predicates, lossless DPO
derivation replay across taxonomy levels L1, L2, and L3, exact conditional
mutual information and Dirichlet normalization invariants, Causal Derivation
DAG re-entrancy, parallel independence, critical pairs, local confluence, and
box-covering fractal dimension, matched-ladder prequential CFG vs CSG parity
as `alpha_ctx -> infinity` and positive cross-city compression gain, 4-way
matched-seed CFG vs CSG constructive ablation with L1 fidelity, bit-exact
determinism, and Neutrality Declaration Section 3.6 Care-Ethics Firewall
enforcement.

## 4. Dependencies

`syntaxis::typed_hrg`, `calx::random`.

## 5. References

Habel, Heckel, and Taentzer (1996), *Fundamenta Informaticae* 26(3-4); Johnson
(1998), *Comput. Linguist.* 24(4); Ehrig, Ehrig, Prange, and Taentzer (2006),
*Fundamentals of Algebraic Graph Transformation*; Lambers, Ehrig, and Orejas
(2006), *ICGT 2006*; Miller (1955) / Paninski (2003), *Neural Computation*
15(6); Song, Havlin, and Makse (2005, 2007), *Nature* 433 / *PRE* 75.
