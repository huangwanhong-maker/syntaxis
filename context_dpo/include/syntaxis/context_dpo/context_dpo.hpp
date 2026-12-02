// Typed Probabilistic Context-Sensitive Double-Pushout (DPO) Graph Grammar
// with Negative Application Conditions (NAC), Ambient Spatial-Relational
// Context Conditioning, Causal Derivation-DAG Critical-Pair / Parallel-
// Independence / Confluence Analysis, Exact Context Information Gain,
// Context-Sensitive Constructive Procedural City Generation, and Neutrality
// Declaration Section 3.6 Care-Ethics Firewall (syntaxis::context_dpo,
// ADR 0204 Tier 1).
//
// Strictly pure header-only C++20: zero file I/O, zero network I/O, zero
// stdout/stderr I/O, zero global mutable state, pure 7-bit ASCII, deterministic
// calx::random::Stream sampling, depending only on the C++20 standard library,
// syntaxis::typed_hrg, and calx::random.
//
// References:
// - Habel, Heckel, and Taentzer (1996), Graph grammars with negative
//   application conditions, Fundamenta Informaticae 26(3-4).
// - Johnson (1998), PCFG models of linguistic tree representations,
//   Comput. Linguist. 24(4).
// - Ehrig, Ehrig, Prange, and Taentzer (2006), Fundamentals of Algebraic
//   Graph Transformation, Springer Monographs in Theoretical Computer Science.
// - Lambers, Ehrig, and Orejas (2006), Conflict detection for graph
//   transformation with negative application conditions, ICGT 2006.
// - Miller (1955), Note on the bias of information estimates; Paninski (2003),
//   Estimation of entropy and mutual information, Neural Computation 15(6).
// - Song, Havlin, and Makse (2005, 2007), Self-similarity of complex networks,
//   Nature 433 / PRE 75.

#pragma once

#include <syntaxis/typed_hrg/typed_hrg.hpp>
#include <calx/random/stream.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace syntaxis::context_dpo {

// Re-export core typed_hrg symbols cleanly without duplication.
using typed_hrg::AdmittedUrbanPurposeGuard;
using typed_hrg::DerivationStep;
using typed_hrg::DerivationTree;
using typed_hrg::EdgeKind;
using typed_hrg::FirewallVerdict;
using typed_hrg::HRGChildHyperedge;
using typed_hrg::HRGEdge;
using typed_hrg::HRGInternalNode;
using typed_hrg::HRGRule;
using typed_hrg::InductionOptions;
using typed_hrg::Level1Family;
using typed_hrg::NodeAttributes;
using typed_hrg::NodeType;
using typed_hrg::Nonterminal;
using typed_hrg::PurposeMode;
using typed_hrg::TypedEdge;
using typed_hrg::TypedGraph;
using typed_hrg::TypedHRG;
using typed_hrg::TypedHRGResult;
using typed_hrg::TypedNode;
using typed_hrg::TypeLattice;
using typed_hrg::kNoStep;

using typed_hrg::ablate_grammar_bridges;
using typed_hrg::algebraic_connectivity_l2;
using typed_hrg::edge_forman_ricci;
using typed_hrg::evaluate_urban_grammar_firewall;
using typed_hrg::gmcc_survival;
using typed_hrg::has_prohibited_attribute_name;
using typed_hrg::induce_typed_hrg;
using typed_hrg::is_admitted_purpose;
using typed_hrg::lifeline_reachability_under_shock;
using typed_hrg::mean_forman_ricci;
using typed_hrg::percolation_thresholds;
using typed_hrg::replay_derivation;
using typed_hrg::sample_resilient_city;
using typed_hrg::schneider_r_random;
using typed_hrg::schneider_r_targeted;

constexpr std::size_t kNoNode = std::numeric_limits<std::size_t>::max();

// ============================================================================
// 1. Ambient Spatial-Relational Context Signature & Formal NAC Specification
// ============================================================================

constexpr bool is_backbone_type(const NodeType& t) noexcept {
  return t.l1 == static_cast<std::uint8_t>(Level1Family::LifelineAndMetabolicInfrastructure) ||
         t.l1 == static_cast<std::uint8_t>(Level1Family::SocialAndCivicCommons) ||
         t.l1 == static_cast<std::uint8_t>(Level1Family::MobilityAndInterface);
}

constexpr bool is_bluegreen_type(const NodeType& t) noexcept {
  return t.l1 == static_cast<std::uint8_t>(Level1Family::EcologicalAndBlueGreenCommons);
}

constexpr std::uint8_t parent_rank_bucket(std::size_t rank) noexcept {
  if (rank == 0) return 0u;
  if (rank == 1) return 1u;
  if (rank == 2) return 2u;
  return 3u;
}

struct AmbientContextSignature {
  static constexpr std::uint32_t kNumCoarseContexts = 12u;  // 2 * 2 * 3
  static constexpr std::uint32_t kNumFineContexts = 96u;    // 4 * 2 * 2 * 3 * 2

  std::uint8_t parent_nt_class = 0;         // 0..3 rank bucket (Johnson 1998)
  bool ambient_lifeline_present = false;    // Lifeline or Civic within 2 hops
  bool ambient_bluegreen_present = false;   // Ecological/BlueGreen within 2 hops
  std::uint8_t ambient_degree_regime = 0;   // 0: <2.5, 1: 2.5..4.5, 2: >4.5
  bool ambient_family_diversity = false;    // >= 3 distinct L1 families in 2-hop C(K)

  // Continuous diagnostic summaries of the 2-hop ambient neighborhood.
  double mean_ext_deg = 0.0;
  std::size_t ambient_node_count = 0;
  std::size_t ambient_family_count = 0;

  constexpr std::uint32_t ctx_coarse() const noexcept {
    const std::uint32_t l = ambient_lifeline_present ? 1u : 0u;
    const std::uint32_t m = ambient_family_diversity ? 1u : 0u;
    const std::uint32_t d = static_cast<std::uint32_t>(
        ambient_degree_regime < 3u ? ambient_degree_regime : 2u);
    return (l * 2u + m) * 3u + d;
  }

  constexpr std::uint32_t ctx_fine() const noexcept {
    const std::uint32_t p = static_cast<std::uint32_t>(
        parent_nt_class < 4u ? parent_nt_class : 3u);
    const std::uint32_t l = ambient_lifeline_present ? 1u : 0u;
    const std::uint32_t b = ambient_bluegreen_present ? 1u : 0u;
    const std::uint32_t d = static_cast<std::uint32_t>(
        ambient_degree_regime < 3u ? ambient_degree_regime : 2u);
    const std::uint32_t m = ambient_family_diversity ? 1u : 0u;
    return (((p * 2u + l) * 2u + b) * 3u + d) * 2u + m;
  }

  constexpr bool discrete_equal(const AmbientContextSignature& o) const noexcept {
    return ctx_fine() == o.ctx_fine();
  }

  constexpr bool coarse_equal(const AmbientContextSignature& o) const noexcept {
    return ctx_coarse() == o.ctx_coarse();
  }

  constexpr bool operator==(const AmbientContextSignature& o) const noexcept {
    return discrete_equal(o);
  }
  constexpr bool operator!=(const AmbientContextSignature& o) const noexcept {
    return !discrete_equal(o);
  }
};

struct AmbientNeighborhood {
  AmbientContextSignature signature{};
  std::vector<std::size_t> nodes_2hop;
  std::vector<std::size_t> edges_2hop;
};

// Extract the 1-hop and 2-hop ambient neighborhood C(K; G_t) = N_{<=2}(K) \ int(S)
// and compute its exact 5-axis discrete context signature phi(C).
template <typename NodeAllowedFn, typename EdgeAllowedFn>
inline AmbientNeighborhood extract_ambient_neighborhood_filtered(
    const TypedGraph& host,
    const std::vector<std::size_t>& interface_nodes,
    std::uint8_t parent_nt_class,
    NodeAllowedFn&& node_allowed,
    EdgeAllowedFn&& edge_allowed) {
  AmbientNeighborhood out{};
  out.signature.parent_nt_class = parent_nt_class < 4u ? parent_nt_class : 3u;
  const std::size_t n = host.node_count();
  if (n == 0 || interface_nodes.empty()) return out;

  // Bounded 2-hop BFS from interface_nodes using small local visitation map.
  std::map<std::size_t, std::uint8_t> dist;
  std::vector<std::size_t> q;
  q.reserve(32);

  double deg_sum = 0.0;
  std::size_t valid_k = 0;

  for (std::size_t u : interface_nodes) {
    if (u >= n || !node_allowed(u)) continue;
    ++valid_k;
    std::size_t ext_d = 0;
    for (const auto& [v, eidx] : host.adj[u]) {
      if (node_allowed(v) && edge_allowed(eidx)) ++ext_d;
    }
    deg_sum += static_cast<double>(ext_d);
    if (dist.find(u) == dist.end()) {
      dist.emplace(u, static_cast<std::uint8_t>(0));
      q.push_back(u);
    }
  }

  if (valid_k == 0) return out;

  std::size_t head = 0;
  while (head < q.size()) {
    const std::size_t u = q[head++];
    const std::uint8_t du = dist[u];
    if (du >= 2u) continue;
    for (const auto& [v, eidx] : host.adj[u]) {
      if (!node_allowed(v) || !edge_allowed(eidx)) continue;
      if (dist.find(v) == dist.end()) {
        dist.emplace(v, static_cast<std::uint8_t>(du + 1u));
        q.push_back(v);
      }
    }
  }

  std::sort(q.begin(), q.end());
  out.nodes_2hop = q;

  // Collect all allowed edges inside N_{<=2}(K) that are within 2 hops of K.
  std::set<std::size_t> edge_set;
  std::uint8_t fam_mask = 0u;
  bool has_lifeline = false;
  bool has_bluegreen = false;

  for (std::size_t u : out.nodes_2hop) {
    const NodeType& t = host.nodes[u].type;
    if (t.l1 < TypeLattice::kLevel1Count) {
      fam_mask = static_cast<std::uint8_t>(fam_mask | (1u << t.l1));
    }
    if (TypeLattice::is_lifeline_or_civic(t)) has_lifeline = true;
    if (is_bluegreen_type(t)) has_bluegreen = true;

    const std::uint8_t du = dist[u];
    for (const auto& [v, eidx] : host.adj[u]) {
      if (!node_allowed(v) || !edge_allowed(eidx)) continue;
      const auto it = dist.find(v);
      if (it != dist.end() && (du < 2u || it->second < 2u)) {
        edge_set.insert(eidx);
      }
    }
  }
  out.edges_2hop.assign(edge_set.begin(), edge_set.end());

  std::size_t fam_cnt = 0;
  for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
    if ((fam_mask & (1u << f)) != 0u) ++fam_cnt;
  }

  const double mean_d = deg_sum / static_cast<double>(valid_k);
  std::uint8_t d_regime = 0u;
  if (mean_d > 4.5) d_regime = 2u;
  else if (mean_d >= 2.5) d_regime = 1u;
  else d_regime = 0u;

  out.signature.ambient_lifeline_present = has_lifeline;
  out.signature.ambient_bluegreen_present = has_bluegreen;
  out.signature.ambient_degree_regime = d_regime;
  out.signature.ambient_family_diversity = (fam_cnt >= 3u);
  out.signature.mean_ext_deg = mean_d;
  out.signature.ambient_node_count = out.nodes_2hop.size();
  out.signature.ambient_family_count = fam_cnt;
  return out;
}

inline AmbientNeighborhood extract_ambient_neighborhood(
    const TypedGraph& host,
    const std::vector<std::size_t>& interface_nodes,
    std::uint8_t parent_nt_class = 0u,
    const std::vector<std::uint8_t>* excluded_nodes = nullptr) {
  return extract_ambient_neighborhood_filtered(
      host, interface_nodes, parent_nt_class,
      [&](std::size_t u) noexcept -> bool {
        if (excluded_nodes != nullptr && u < excluded_nodes->size() && (*excluded_nodes)[u]) {
          return false;
        }
        return true;
      },
      [](std::size_t) noexcept -> bool { return true; });
}

inline AmbientContextSignature extract_ambient_context(
    const TypedGraph& host,
    const std::vector<std::size_t>& interface_nodes,
    std::uint8_t parent_nt_class = 0u,
    const std::vector<std::uint8_t>* excluded_nodes = nullptr) {
  return extract_ambient_neighborhood(host, interface_nodes, parent_nt_class, excluded_nodes)
      .signature;
}

// Formal Negative Application Conditions (Habel-Heckel-Taentzer 1996).
enum class NacKind : std::uint8_t {
  CutBottleneck = 1u << 0,
  MonoFunctionalEnclave = 1u << 1,
  LifelineIsolation = 1u << 2
};

constexpr std::uint8_t kNacNone = 0u;
constexpr std::uint8_t kNacCutBottleneck = static_cast<std::uint8_t>(NacKind::CutBottleneck);
constexpr std::uint8_t kNacMonoFunctionalEnclave =
    static_cast<std::uint8_t>(NacKind::MonoFunctionalEnclave);
constexpr std::uint8_t kNacLifelineIsolation =
    static_cast<std::uint8_t>(NacKind::LifelineIsolation);
constexpr std::uint8_t kNacAll =
    kNacCutBottleneck | kNacMonoFunctionalEnclave | kNacLifelineIsolation;

struct NacSpec {
  bool enable_cut_bottleneck = true;
  bool enable_mono_functional_enclave = true;
  bool enable_lifeline_isolation = true;
  std::size_t enclave_min_shelter_nodes = 4;
  std::size_t lifeline_max_hops = 3;

  constexpr std::uint8_t mask() const noexcept {
    std::uint8_t m = 0u;
    if (enable_cut_bottleneck) m = static_cast<std::uint8_t>(m | kNacCutBottleneck);
    if (enable_mono_functional_enclave) {
      m = static_cast<std::uint8_t>(m | kNacMonoFunctionalEnclave);
    }
    if (enable_lifeline_isolation) m = static_cast<std::uint8_t>(m | kNacLifelineIsolation);
    return m;
  }
};

// General algebraic NAC pattern n: L -> N (Habel-Heckel-Taentzer 1996).
// A match m: L -> G violates this NAC iff there exists a typed graph morphism
// q: N -> G extending m (q(n(v)) = m(v) for all v in L) that is injective on
// N \ n(L).
struct NacPattern {
  std::string name;
  TypedGraph forbidden{};
  std::vector<std::size_t> l_to_n_map;
  int level = 1;
};

struct NacEvaluation {
  bool passed = true;
  std::uint8_t violated_mask = 0u;
  bool cut_bottleneck_violated = false;
  bool mono_enclave_violated = false;
  bool lifeline_isolation_violated = false;
  bool algebraic_pattern_violated = false;
};

// ============================================================================
// 2. Algebraic Typed DPO Span, Gluing Verification & Pushout Execution
// ============================================================================

struct DpoRule {
  std::uint32_t id = 0;
  std::uint32_t lhs_nonterminal = 0;
  std::uint32_t hrg_rule_id = 0;
  std::size_t boundary_rank = 0;
  int level = 1;

  // Typed algebraic span L <-l- K -r-> R.
  TypedGraph L{};
  TypedGraph K{};
  TypedGraph R{};
  std::vector<std::size_t> l_node_map;  // K vertex idx -> L vertex idx
  std::vector<std::size_t> r_node_map;  // K vertex idx -> R vertex idx

  // Formal NAC specifications attached to this production.
  std::vector<NacPattern> nacs;
  std::uint8_t enabled_nac_mask = kNacAll;
  bool is_leaf = true;
  // Optional child-attachment counts per R vertex (non-zero on vertices hosting
  // unexpanded child hyperedges so non-leaf separator vertices are not misread
  // as degree-1 dead-end leaves).
  std::vector<std::size_t> r_child_attachments;
  std::string canonical_key;

  bool is_pure_expansion() const noexcept {
    return L.node_count() == K.node_count() && L.edge_count() == K.edge_count();
  }
};

struct DpoMatch {
  std::vector<std::size_t> node_map;  // L vertex idx -> host G vertex idx
};

struct DpoGluingCheck {
  bool valid = false;
  bool morphism_valid = false;
  bool identification_ok = false;
  bool dangling_ok = false;
  std::vector<std::size_t> identification_violations;
  std::vector<std::size_t> dangling_vertices;
};

struct DpoApplyOptions {
  bool check_types = true;
  bool check_edge_kinds = true;
  bool enforce_nacs = false;
  NacSpec nac_spec{};
  bool alternative_higher_rank_exists = true;
  bool alternative_mixed_use_exists = true;
  bool alternative_connected_exists = true;
  std::uint8_t parent_nt_class = 0u;
  double rotation_angle = 0.0;
  bool use_exact_r_coords = false;
};

struct DpoStepReceipt {
  bool gluing_valid = false;
  bool nac_passed = true;
  std::uint8_t violated_nac_mask = 0u;
  std::vector<std::size_t> added_nodes;
  std::vector<std::pair<std::size_t, std::size_t>> added_edges;
  std::vector<std::size_t> interface_nodes;
  std::vector<std::size_t> deleted_host_nodes;
  std::vector<std::size_t> host_to_out;
  DpoGluingCheck gluing_check{};
  AmbientContextSignature context{};
};

struct DpoApplyResult {
  TypedGraph graph{};
  DpoStepReceipt receipt{};
};

// Construct an exact DPO span L <- K -> R from an induced TypedHRG rule.
inline DpoRule make_dpo_rule_from_hrg(const TypedHRG& grammar,
                                      std::uint32_t rule_id,
                                      const NacSpec& nac_spec = {}) {
  DpoRule out{};
  if (rule_id >= grammar.rules.size()) return out;
  const HRGRule& hr = grammar.rules[rule_id];
  const std::size_t k = hr.boundary_rank;
  const std::size_t m = hr.internal_nodes.size();

  out.id = hr.id;
  out.lhs_nonterminal = hr.lhs_nonterminal;
  out.hrg_rule_id = hr.id;
  out.boundary_rank = k;
  out.level = grammar.level;
  out.enabled_nac_mask = nac_spec.mask();
  out.is_leaf = hr.child_hyperedges.empty();
  out.canonical_key = hr.canonical_key;
  out.l_node_map.resize(k);
  out.r_node_map.resize(k);

  const Nonterminal* nt_ptr =
      hr.lhs_nonterminal < grammar.nonterminals.size()
          ? &grammar.nonterminals[hr.lhs_nonterminal]
          : nullptr;

  for (std::size_t i = 0; i < k; ++i) {
    NodeType pt{};
    if (nt_ptr != nullptr && i < nt_ptr->port_node_types.size()) {
      pt = nt_ptr->port_node_types[i];
    }
    out.K.add_node(0.0, 0.0, pt, NodeAttributes{});
    out.L.add_node(0.0, 0.0, pt, NodeAttributes{});
    out.R.add_node(0.0, 0.0, pt, NodeAttributes{});
    out.l_node_map[i] = i;
    out.r_node_map[i] = i;
  }

  for (std::size_t j = 0; j < m; ++j) {
    const HRGInternalNode& in = hr.internal_nodes[j];
    out.R.add_node(in.dx, in.dy, in.type, in.attr);
  }
  for (const auto& e : hr.terminal_edges) {
    if (e.u < k + m && e.v < k + m) {
      out.R.add_edge(e.u, e.v, e.kind, e.weight);
    }
  }

  out.r_child_attachments.assign(k + m, 0);
  for (const auto& ch : hr.child_hyperedges) {
    for (std::size_t ap : ch.attachment_ports) {
      if (ap < k + m) ++out.r_child_attachments[ap];
    }
  }
  return out;
}

// Verify Ehrig et al. (2006) DPO Gluing Condition (Identification + Dangling)
// and typed graph morphism validity for a candidate match m: L -> G.
inline DpoGluingCheck verify_dpo_gluing_condition(const TypedGraph& host,
                                                  const DpoRule& rule,
                                                  const DpoMatch& match,
                                                  bool check_types = true,
                                                  bool check_edge_kinds = true) {
  DpoGluingCheck res{};
  const std::size_t nl = rule.L.node_count();
  const std::size_t nk = rule.K.node_count();
  const std::size_t nr = rule.R.node_count();
  const std::size_t ng = host.node_count();

  // 1. Validate span morphisms l: K -> L and r: K -> R are injective.
  if (rule.l_node_map.size() != nk || rule.r_node_map.size() != nk) return res;
  std::vector<std::size_t> l_to_k(nl, kNoNode);
  std::vector<std::uint8_t> r_in_k(nr, 0u);
  for (std::size_t ki = 0; ki < nk; ++ki) {
    const std::size_t lv = rule.l_node_map[ki];
    const std::size_t rv = rule.r_node_map[ki];
    if (lv >= nl || rv >= nr) return res;
    if (l_to_k[lv] != kNoNode || r_in_k[rv] != 0u) return res;
    l_to_k[lv] = ki;
    r_in_k[rv] = 1u;
  }

  // 2. Validate typed graph homomorphism m: L -> G.
  if (match.node_map.size() != nl) return res;
  for (std::size_t lv = 0; lv < nl; ++lv) {
    const std::size_t gv = match.node_map[lv];
    if (gv >= ng) return res;
    if (check_types &&
        host.nodes[gv].type.project_to_level(rule.level) !=
            rule.L.nodes[lv].type.project_to_level(rule.level)) {
      return res;
    }
  }

  std::set<std::pair<std::size_t, std::size_t>> matched_host_edges;
  std::map<std::pair<std::size_t, std::size_t>, std::vector<std::size_t>> edge_preimages;
  std::vector<std::uint8_t> l_edge_in_k(rule.L.edge_count(), 0u);

  for (std::size_t ei = 0; ei < rule.L.edge_count(); ++ei) {
    const TypedEdge& le = rule.L.edges[ei];
    const std::size_t gu = match.node_map[le.u];
    const std::size_t gv = match.node_map[le.v];
    if (gu == gv) return res;
    const TypedEdge* ge = host.find_edge(gu, gv);
    if (ge == nullptr) return res;
    if (check_edge_kinds && ge->kind != le.kind) return res;

    const std::size_t a = std::min(gu, gv);
    const std::size_t b = std::max(gu, gv);
    matched_host_edges.insert({a, b});
    edge_preimages[{a, b}].push_back(ei);

    if (l_to_k[le.u] != kNoNode && l_to_k[le.v] != kNoNode) {
      const TypedEdge* ke = rule.K.find_edge(l_to_k[le.u], l_to_k[le.v]);
      if (ke != nullptr && (!check_edge_kinds || ke->kind == le.kind)) {
        l_edge_in_k[ei] = 1u;
      }
    }
  }

  res.morphism_valid = true;
  res.identification_ok = true;
  res.dangling_ok = true;

  // 3. Identification Condition: if x != y in L have m(x) = m(y), both must lie in l(K).
  std::map<std::size_t, std::vector<std::size_t>> node_preimages;
  for (std::size_t lv = 0; lv < nl; ++lv) {
    node_preimages[match.node_map[lv]].push_back(lv);
  }
  for (const auto& [gv, pre] : node_preimages) {
    (void)gv;
    if (pre.size() <= 1u) continue;
    for (std::size_t lv : pre) {
      if (l_to_k[lv] == kNoNode) {
        res.identification_ok = false;
        res.identification_violations.push_back(lv);
      }
    }
  }
  for (const auto& [ep, pre] : edge_preimages) {
    (void)ep;
    if (pre.size() <= 1u) continue;
    for (std::size_t ei : pre) {
      if (l_edge_in_k[ei] == 0u) {
        res.identification_ok = false;
        res.identification_violations.push_back(nl + ei);
      }
    }
  }

  // 4. Dangling Condition: no deleted vertex v in L \ l(K) may have an incident edge
  // in E_G \ m_E(E_L).
  for (std::size_t lv = 0; lv < nl; ++lv) {
    if (l_to_k[lv] != kNoNode) continue;
    const std::size_t gv = match.node_map[lv];
    bool has_dangling = false;
    for (const auto& [nbr, eidx] : host.adj[gv]) {
      (void)eidx;
      const std::size_t a = std::min(gv, nbr);
      const std::size_t b = std::max(gv, nbr);
      if (matched_host_edges.find({a, b}) == matched_host_edges.end()) {
        has_dangling = true;
        break;
      }
    }
    if (has_dangling) {
      res.dangling_ok = false;
      res.dangling_vertices.push_back(lv);
    }
  }

  res.valid = res.morphism_valid && res.identification_ok && res.dangling_ok;
  return res;
}

// Check whether an algebraic NAC pattern n: L -> N is violated by match m: L -> G
// (exists typed morphism q: N -> G with q o n = m, injective on N \ n(L)).
inline bool nac_pattern_violated(const TypedGraph& host,
                                 const DpoRule& rule,
                                 const DpoMatch& match,
                                 const NacPattern& nac,
                                 bool check_types = true,
                                 bool check_edge_kinds = true) {
  const std::size_t nl = rule.L.node_count();
  const std::size_t nn = nac.forbidden.node_count();
  const std::size_t ng = host.node_count();
  if (nac.l_to_n_map.size() != nl || match.node_map.size() != nl || nn == 0 || ng == 0) {
    return false;
  }

  std::vector<std::size_t> q(nn, kNoNode);
  std::vector<std::uint8_t> pinned(nn, 0u);
  std::vector<std::uint8_t> used_host(ng, 0u);

  for (std::size_t lv = 0; lv < nl; ++lv) {
    const std::size_t nv = nac.l_to_n_map[lv];
    const std::size_t gv = match.node_map[lv];
    if (nv >= nn || gv >= ng) return false;
    if (pinned[nv] && q[nv] != gv) return false;
    q[nv] = gv;
    pinned[nv] = 1u;
    used_host[gv] = 1u;
  }

  // Verify already-pinned nodes and edges in N match G.
  for (std::size_t nv = 0; nv < nn; ++nv) {
    if (!pinned[nv]) continue;
    if (check_types &&
        host.nodes[q[nv]].type.project_to_level(nac.level) !=
            nac.forbidden.nodes[nv].type.project_to_level(nac.level)) {
      return false;
    }
  }
  for (const auto& ne : nac.forbidden.edges) {
    if (pinned[ne.u] && pinned[ne.v]) {
      const TypedEdge* ge = host.find_edge(q[ne.u], q[ne.v]);
      if (ge == nullptr || (check_edge_kinds && ge->kind != ne.kind)) return false;
    }
  }

  std::vector<std::size_t> free_nodes;
  for (std::size_t nv = 0; nv < nn; ++nv) {
    if (!pinned[nv]) free_nodes.push_back(nv);
  }
  if (free_nodes.empty()) return true;

  // Order free_nodes so vertices adjacent to pinned/earlier vertices are assigned first.
  std::vector<std::size_t> ordered_free;
  std::vector<std::uint8_t> assigned = pinned;
  ordered_free.reserve(free_nodes.size());
  while (ordered_free.size() < free_nodes.size()) {
    std::size_t best_nv = kNoNode;
    std::size_t best_deg = 0;
    for (std::size_t nv : free_nodes) {
      if (assigned[nv]) continue;
      std::size_t ad = 0;
      for (const auto& [nb, eidx] : nac.forbidden.adj[nv]) {
        (void)eidx;
        if (assigned[nb]) ++ad;
      }
      if (best_nv == kNoNode || ad > best_deg) {
        best_nv = nv;
        best_deg = ad;
      }
    }
    if (best_nv == kNoNode) break;
    ordered_free.push_back(best_nv);
    assigned[best_nv] = 1u;
  }

  // Bounded backtracking search for extending morphism q: N -> G.
  std::size_t nodes_visited = 0;
  constexpr std::size_t kMaxSearchStates = 4096;

  auto dfs = [&](auto&& self, std::size_t idx) -> bool {
    if (idx == ordered_free.size()) return true;
    if (++nodes_visited > kMaxSearchStates) return false;
    const std::size_t nv = ordered_free[idx];
    const NodeType ntype = nac.forbidden.nodes[nv].type.project_to_level(nac.level);

    // Restrict candidates to neighbors of an already-mapped neighbor of nv if available.
    std::vector<std::size_t> cands;
    std::size_t anchor_nb = kNoNode;
    for (const auto& [nb, eidx] : nac.forbidden.adj[nv]) {
      (void)eidx;
      if (q[nb] != kNoNode) {
        anchor_nb = nb;
        break;
      }
    }
    if (anchor_nb != kNoNode) {
      const std::size_t ga = q[anchor_nb];
      for (const auto& [gv, eidx] : host.adj[ga]) {
        (void)eidx;
        if (!used_host[gv]) cands.push_back(gv);
      }
    } else {
      cands.reserve(ng);
      for (std::size_t gv = 0; gv < ng; ++gv) {
        if (!used_host[gv]) cands.push_back(gv);
      }
    }

    for (std::size_t gv : cands) {
      if (check_types && host.nodes[gv].type.project_to_level(nac.level) != ntype) continue;
      bool ok = true;
      for (const auto& [nb, eidx] : nac.forbidden.adj[nv]) {
        if (q[nb] == kNoNode) continue;
        const TypedEdge* ge = host.find_edge(gv, q[nb]);
        if (ge == nullptr || (check_edge_kinds && ge->kind != nac.forbidden.edges[eidx].kind)) {
          ok = false;
          break;
        }
      }
      if (!ok) continue;
      q[nv] = gv;
      used_host[gv] = 1u;
      if (self(self, idx + 1u)) return true;
      q[nv] = kNoNode;
      used_host[gv] = 0u;
    }
    return false;
  };

  return dfs(dfs, 0u);
}

// Fast zero-copy evaluation of the 3 structural urban-resilience NAC predicates
// on a proposed DPO rule application onto live host graph `host`.
template <typename NodeAllowedFn, typename EdgeAllowedFn>
inline NacEvaluation evaluate_structural_nacs_filtered(
    const TypedGraph& host,
    const DpoRule& rule,
    const std::vector<std::size_t>& interface_host_nodes,
    const AmbientContextSignature& ctx,
    const NacSpec& spec,
    bool alt_higher_rank_exists,
    bool alt_mixed_use_exists,
    bool alt_connected_exists,
    NodeAllowedFn&& node_allowed,
    EdgeAllowedFn&& edge_allowed) {
  NacEvaluation ev{};
  const std::uint8_t active_mask =
      static_cast<std::uint8_t>(spec.mask() & rule.enabled_nac_mask);
  if (active_mask == 0u) return ev;

  const std::size_t nr = rule.R.node_count();
  const std::size_t nk = rule.K.node_count();
  std::vector<std::size_t> r_to_k(nr, kNoNode);
  for (std::size_t ki = 0; ki < nk && ki < rule.r_node_map.size(); ++ki) {
    if (rule.r_node_map[ki] < nr) r_to_k[rule.r_node_map[ki]] = ki;
  }

  std::vector<std::size_t> new_r_nodes;
  std::vector<std::size_t> new_shelter_r_nodes;
  new_r_nodes.reserve(nr);
  for (std::size_t rv = 0; rv < nr; ++rv) {
    if (r_to_k[rv] != kNoNode) continue;
    new_r_nodes.push_back(rv);
    if (TypeLattice::is_shelter(rule.R.nodes[rv].type)) {
      new_shelter_r_nodes.push_back(rv);
    }
  }

  if (new_shelter_r_nodes.empty()) return ev;

  // 1. NAC_CutBottleneck:
  // Forbids introducing a degree-1 / cut-vertex shelter cluster when ambient degree
  // regime is already fragile (ambient_degree_regime == 0) and an alternative
  // higher-rank rule exists.
  if ((active_mask & kNacCutBottleneck) != 0u && alt_higher_rank_exists &&
      ctx.ambient_degree_regime == 0u && !interface_host_nodes.empty()) {
    std::size_t cross_boundary_edges = 0;
    for (const auto& e : rule.R.edges) {
      const bool u_in_k = (r_to_k[e.u] != kNoNode);
      const bool v_in_k = (r_to_k[e.v] != kNoNode);
      if (u_in_k != v_in_k) ++cross_boundary_edges;
    }
    bool has_deg1_shelter = false;
    for (std::size_t sv : new_shelter_r_nodes) {
      const std::size_t child_att =
          sv < rule.r_child_attachments.size() ? rule.r_child_attachments[sv] : 0u;
      if (rule.R.degree(sv) + child_att <= 1u) {
        has_deg1_shelter = true;
        break;
      }
    }
    const bool is_cut_cluster =
        (interface_host_nodes.size() == 1u) || (cross_boundary_edges <= 1u) || has_deg1_shelter;
    if (is_cut_cluster) {
      ev.cut_bottleneck_violated = true;
      ev.violated_mask = static_cast<std::uint8_t>(ev.violated_mask | kNacCutBottleneck);
    }
  }

  // 2. NAC_MonoFunctionalEnclave:
  // Forbids expanding a purely mono-functional residential/shelter leaf
  // (>= enclave_min_shelter_nodes nodes all l1 == 0) inside an already
  // mono-functional ambient neighborhood (ambient_family_diversity == 0)
  // when a mixed-use alternative exists.
  if ((active_mask & kNacMonoFunctionalEnclave) != 0u && alt_mixed_use_exists &&
      rule.is_leaf && !ctx.ambient_family_diversity &&
      new_r_nodes.size() >= spec.enclave_min_shelter_nodes &&
      new_shelter_r_nodes.size() == new_r_nodes.size()) {
    ev.mono_enclave_violated = true;
    ev.violated_mask = static_cast<std::uint8_t>(ev.violated_mask | kNacMonoFunctionalEnclave);
  }

  // 3. NAC_LifelineIsolation:
  // Forbids expanding a shelter cluster without at least one path of length <= 3
  // to a Lifeline, Civic, or Mobility backbone node when an alternative connected
  // production exists.
  if ((active_mask & kNacLifelineIsolation) != 0u && alt_connected_exists &&
      !interface_host_nodes.empty()) {
    const std::size_t max_h = spec.lifeline_max_hops;
    std::vector<std::size_t> r_dist(nr, kNoNode);
    std::vector<std::size_t> rq;
    rq.reserve(nr);
    for (std::size_t sv : new_shelter_r_nodes) {
      r_dist[sv] = 0u;
      rq.push_back(sv);
    }

    bool reached_backbone = false;
    std::size_t rhead = 0;
    while (rhead < rq.size() && !reached_backbone) {
      const std::size_t u = rq[rhead++];
      const std::size_t du = r_dist[u];
      if (du > 0u && r_to_k[u] == kNoNode && is_backbone_type(rule.R.nodes[u].type)) {
        reached_backbone = true;
        break;
      }
      if (du >= max_h) continue;
      for (const auto& [v, eidx] : rule.R.adj[u]) {
        (void)eidx;
        if (r_dist[v] == kNoNode) {
          r_dist[v] = du + 1u;
          rq.push_back(v);
        }
      }
    }

    if (!reached_backbone && host.node_count() > 0) {
      // Continue bounded multi-source BFS across interface ports K into live host G_t.
      std::map<std::size_t, std::size_t> h_dist;
      std::queue<std::pair<std::size_t, std::size_t>> hq;
      for (std::size_t ki = 0; ki < nk && ki < rule.r_node_map.size(); ++ki) {
        const std::size_t rv = rule.r_node_map[ki];
        if (rv >= nr || r_dist[rv] > max_h) continue;
        if (ki >= interface_host_nodes.size()) continue;
        const std::size_t hv = interface_host_nodes[ki];
        if (hv >= host.node_count() || !node_allowed(hv)) continue;
        if (is_backbone_type(host.nodes[hv].type)) {
          reached_backbone = true;
          break;
        }
        const auto it = h_dist.find(hv);
        if (it == h_dist.end() || r_dist[rv] < it->second) {
          h_dist[hv] = r_dist[rv];
          hq.push({hv, r_dist[rv]});
        }
      }
      while (!hq.empty() && !reached_backbone) {
        const auto [u, du] = hq.front();
        hq.pop();
        if (du > h_dist[u] || du >= max_h) continue;
        for (const auto& [v, eidx] : host.adj[u]) {
          if (!node_allowed(v) || !edge_allowed(eidx)) continue;
          const std::size_t nd = du + 1u;
          if (is_backbone_type(host.nodes[v].type)) {
            reached_backbone = true;
            break;
          }
          if (nd < max_h) {
            const auto it = h_dist.find(v);
            if (it == h_dist.end() || nd < it->second) {
              h_dist[v] = nd;
              hq.push({v, nd});
            }
          }
        }
      }
    }

    if (!reached_backbone) {
      ev.lifeline_isolation_violated = true;
      ev.violated_mask = static_cast<std::uint8_t>(ev.violated_mask | kNacLifelineIsolation);
    }
  }

  ev.passed = (ev.violated_mask == 0u) && !ev.algebraic_pattern_violated;
  return ev;
}

inline NacEvaluation evaluate_structural_nacs(
    const TypedGraph& host,
    const DpoRule& rule,
    const std::vector<std::size_t>& interface_host_nodes,
    const AmbientContextSignature& ctx,
    const NacSpec& spec = {},
    bool alt_higher_rank_exists = true,
    bool alt_mixed_use_exists = true,
    bool alt_connected_exists = true) {
  return evaluate_structural_nacs_filtered(
      host, rule, interface_host_nodes, ctx, spec,
      alt_higher_rank_exists, alt_mixed_use_exists, alt_connected_exists,
      [](std::size_t) noexcept -> bool { return true; },
      [](std::size_t) noexcept -> bool { return true; });
}

// Execute an exact two-pushout DPO step G <- D -> H on `host` along `match`.
// 1. Verifies Ehrig Identification and Dangling gluing conditions.
// 2. Extracts ambient context phi(C) and evaluates algebraic & structural NACs.
// 3. Forms pushout complement D = G \ m(L \ K) and glues R \ K along K -> H.
inline DpoApplyResult apply_dpo_step(const TypedGraph& host,
                                     const DpoRule& rule,
                                     const DpoMatch& match,
                                     const DpoApplyOptions& opt = {}) {
  DpoApplyResult out{};
  out.receipt.gluing_check = verify_dpo_gluing_condition(
      host, rule, match, opt.check_types, opt.check_edge_kinds);
  out.receipt.gluing_valid = out.receipt.gluing_check.valid;

  if (!out.receipt.gluing_valid) {
    out.graph = host;
    out.receipt.nac_passed = false;
    return out;
  }

  const std::size_t ng = host.node_count();
  const std::size_t nl = rule.L.node_count();
  const std::size_t nk = rule.K.node_count();
  const std::size_t nr = rule.R.node_count();

  // Extract interface host nodes K in host coordinates.
  std::vector<std::size_t> k_host(nk, kNoNode);
  std::vector<std::size_t> l_to_k(nl, kNoNode);
  for (std::size_t ki = 0; ki < nk; ++ki) {
    l_to_k[rule.l_node_map[ki]] = ki;
    k_host[ki] = match.node_map[rule.l_node_map[ki]];
  }
  out.receipt.interface_nodes = k_host;

  // Compute ambient context excluding vertices deleted by L \ K.
  std::vector<std::uint8_t> deleted_host(ng, 0u);
  for (std::size_t lv = 0; lv < nl; ++lv) {
    if (l_to_k[lv] == kNoNode) {
      const std::size_t gv = match.node_map[lv];
      if (!deleted_host[gv]) {
        deleted_host[gv] = 1u;
        out.receipt.deleted_host_nodes.push_back(gv);
      }
    }
  }
  out.receipt.context = extract_ambient_context(host, k_host, opt.parent_nt_class, &deleted_host);

  // Evaluate structural urban-resilience NACs + any attached algebraic NAC patterns.
  NacEvaluation nac_ev = evaluate_structural_nacs_filtered(
      host, rule, k_host, out.receipt.context, opt.nac_spec,
      opt.alternative_higher_rank_exists,
      opt.alternative_mixed_use_exists,
      opt.alternative_connected_exists,
      [&](std::size_t u) noexcept -> bool { return u < ng && deleted_host[u] == 0u; },
      [](std::size_t) noexcept -> bool { return true; });

  for (const auto& np : rule.nacs) {
    if (nac_pattern_violated(host, rule, match, np, opt.check_types, opt.check_edge_kinds)) {
      nac_ev.algebraic_pattern_violated = true;
      nac_ev.passed = false;
    }
  }

  out.receipt.nac_passed = nac_ev.passed;
  out.receipt.violated_nac_mask = nac_ev.violated_mask;

  if (opt.enforce_nacs && !nac_ev.passed) {
    out.graph = host;
    return out;
  }

  // Pushout 1 (Pushout Complement D = G \ m(L \ K)):
  // Identify host edges deleted by E_L \ l(E_K).
  std::set<std::pair<std::size_t, std::size_t>> deleted_host_edges;
  for (const auto& le : rule.L.edges) {
    bool in_k = false;
    if (l_to_k[le.u] != kNoNode && l_to_k[le.v] != kNoNode) {
      const TypedEdge* ke = rule.K.find_edge(l_to_k[le.u], l_to_k[le.v]);
      if (ke != nullptr && (!opt.check_edge_kinds || ke->kind == le.kind)) {
        in_k = true;
      }
    }
    if (!in_k) {
      const std::size_t gu = match.node_map[le.u];
      const std::size_t gv = match.node_map[le.v];
      deleted_host_edges.insert({std::min(gu, gv), std::max(gu, gv)});
    }
  }

  out.receipt.host_to_out.assign(ng, kNoNode);
  for (std::size_t gv = 0; gv < ng; ++gv) {
    if (deleted_host[gv]) continue;
    const TypedNode& nd = host.nodes[gv];
    out.receipt.host_to_out[gv] = out.graph.add_node(nd.x, nd.y, nd.type, nd.attr);
  }
  for (const auto& e : host.edges) {
    if (deleted_host[e.u] || deleted_host[e.v]) continue;
    if (deleted_host_edges.count({std::min(e.u, e.v), std::max(e.u, e.v)}) != 0u) continue;
    out.graph.add_edge(out.receipt.host_to_out[e.u],
                       out.receipt.host_to_out[e.v], e.kind, e.weight);
  }

  // Update interface node indices in H.
  std::vector<std::size_t> k_out(nk, kNoNode);
  double cx = 0.0;
  double cy = 0.0;
  std::size_t c_cnt = 0;
  for (std::size_t ki = 0; ki < nk; ++ki) {
    k_out[ki] = out.receipt.host_to_out[k_host[ki]];
    if (k_out[ki] != kNoNode) {
      cx += out.graph.nodes[k_out[ki]].x;
      cy += out.graph.nodes[k_out[ki]].y;
      ++c_cnt;
    }
  }
  if (c_cnt > 0) {
    cx /= static_cast<double>(c_cnt);
    cy /= static_cast<double>(c_cnt);
  }
  out.receipt.interface_nodes = k_out;

  // Pushout 2 (Gluing H = D +_K R):
  std::vector<std::size_t> r_to_out(nr, kNoNode);
  std::vector<std::size_t> r_to_k(nr, kNoNode);
  for (std::size_t ki = 0; ki < nk; ++ki) {
    r_to_k[rule.r_node_map[ki]] = ki;
    r_to_out[rule.r_node_map[ki]] = k_out[ki];
  }

  const double cs = std::cos(opt.rotation_angle);
  const double sn = std::sin(opt.rotation_angle);
  for (std::size_t rv = 0; rv < nr; ++rv) {
    if (r_to_k[rv] != kNoNode) continue;
    const TypedNode& rn = rule.R.nodes[rv];
    double nx = rn.x;
    double ny = rn.y;
    if (!opt.use_exact_r_coords) {
      nx = cx + cs * rn.x - sn * rn.y;
      ny = cy + sn * rn.x + cs * rn.y;
    }
    const std::size_t nid = out.graph.add_node(nx, ny, rn.type, rn.attr);
    r_to_out[rv] = nid;
    out.receipt.added_nodes.push_back(nid);
  }

  for (const auto& re : rule.R.edges) {
    const std::size_t ou = r_to_out[re.u];
    const std::size_t ov = r_to_out[re.v];
    if (ou == kNoNode || ov == kNoNode || ou == ov) continue;
    if (out.graph.add_edge(ou, ov, re.kind, re.weight)) {
      out.receipt.added_edges.push_back({std::min(ou, ov), std::max(ou, ov)});
    }
  }

  return out;
}

// Standalone Ehrig et al. (2006) + Ambient-Context / NAC Parallel Independence
// checker for two candidate DPO steps (r1, m1) and (r2, m2) on common host `host`.
inline bool are_dpo_steps_parallel_independent(const TypedGraph& host,
                                               const DpoRule& r1,
                                               const DpoMatch& m1,
                                               const DpoRule& r2,
                                               const DpoMatch& m2,
                                               const DpoApplyOptions& opt1 = {},
                                               const DpoApplyOptions& opt2 = {}) {
  const DpoGluingCheck g1 = verify_dpo_gluing_condition(host, r1, m1, opt1.check_types, opt1.check_edge_kinds);
  const DpoGluingCheck g2 = verify_dpo_gluing_condition(host, r2, m2, opt2.check_types, opt2.check_edge_kinds);
  if (!g1.valid || !g2.valid) return false;

  // 1. Check Ehrig structural overlap condition:
  // m1(L1) cap m2(L2) subseteq m1(K1) cap m2(K2) for both vertices and edges.
  auto collect_l_k = [](const DpoRule& r, const DpoMatch& m) {
    std::set<std::size_t> lv_set;
    std::set<std::size_t> kv_set;
    std::vector<std::size_t> l2k(r.L.node_count(), kNoNode);
    for (std::size_t ki = 0; ki < r.K.node_count(); ++ki) {
      l2k[r.l_node_map[ki]] = ki;
      kv_set.insert(m.node_map[r.l_node_map[ki]]);
    }
    for (std::size_t lv = 0; lv < r.L.node_count(); ++lv) {
      lv_set.insert(m.node_map[lv]);
    }
    std::set<std::pair<std::size_t, std::size_t>> le_set;
    std::set<std::pair<std::size_t, std::size_t>> ke_set;
    for (const auto& e : r.L.edges) {
      const std::size_t a = std::min(m.node_map[e.u], m.node_map[e.v]);
      const std::size_t b = std::max(m.node_map[e.u], m.node_map[e.v]);
      le_set.insert({a, b});
      if (l2k[e.u] != kNoNode && l2k[e.v] != kNoNode &&
          r.K.find_edge(l2k[e.u], l2k[e.v]) != nullptr) {
        ke_set.insert({a, b});
      }
    }
    return std::make_tuple(std::move(lv_set), std::move(kv_set),
                           std::move(le_set), std::move(ke_set));
  };

  const auto [lv1, kv1, le1, ke1] = collect_l_k(r1, m1);
  const auto [lv2, kv2, le2, ke2] = collect_l_k(r2, m2);

  for (std::size_t v : lv1) {
    if (lv2.count(v) && (!kv1.count(v) || !kv2.count(v))) return false;
  }
  for (const auto& e : le1) {
    if (le2.count(e) && (!ke1.count(e) || !ke2.count(e))) return false;
  }

  // 2. Check ambient-context & NAC non-interference in both orders:
  // Order 1: apply r1 then evaluate r2 on H1.
  // Order 2: apply r2 then evaluate r1 on H2.
  const DpoApplyResult a1 = apply_dpo_step(host, r1, m1, opt1);
  const DpoApplyResult a2 = apply_dpo_step(host, r2, m2, opt2);
  if (!a1.receipt.gluing_valid || !a2.receipt.gluing_valid) return false;

  DpoMatch m2_in_h1{};
  m2_in_h1.node_map.resize(m2.node_map.size(), kNoNode);
  for (std::size_t i = 0; i < m2.node_map.size(); ++i) {
    const std::size_t hv = m2.node_map[i];
    if (hv >= a1.receipt.host_to_out.size() || a1.receipt.host_to_out[hv] == kNoNode) {
      return false;
    }
    m2_in_h1.node_map[i] = a1.receipt.host_to_out[hv];
  }
  DpoMatch m1_in_h2{};
  m1_in_h2.node_map.resize(m1.node_map.size(), kNoNode);
  for (std::size_t i = 0; i < m1.node_map.size(); ++i) {
    const std::size_t hv = m1.node_map[i];
    if (hv >= a2.receipt.host_to_out.size() || a2.receipt.host_to_out[hv] == kNoNode) {
      return false;
    }
    m1_in_h2.node_map[i] = a2.receipt.host_to_out[hv];
  }

  const DpoApplyResult a2_after_1 = apply_dpo_step(a1.graph, r2, m2_in_h1, opt2);
  const DpoApplyResult a1_after_2 = apply_dpo_step(a2.graph, r1, m1_in_h2, opt1);
  if (!a2_after_1.receipt.gluing_valid || !a1_after_2.receipt.gluing_valid) return false;

  if (a2_after_1.receipt.context != a2.receipt.context) return false;
  if (a1_after_2.receipt.context != a1.receipt.context) return false;
  if (a2_after_1.receipt.nac_passed != a2.receipt.nac_passed ||
      a2_after_1.receipt.violated_nac_mask != a2.receipt.violated_nac_mask) {
    return false;
  }
  if (a1_after_2.receipt.nac_passed != a1.receipt.nac_passed ||
      a1_after_2.receipt.violated_nac_mask != a1.receipt.violated_nac_mask) {
    return false;
  }
  return true;
}

// ============================================================================
// 3. Causal Derivation DAG, Critical-Pair Analyzer & Contextual CSG Model
// ============================================================================

enum class CausalEdgeKind : std::uint8_t {
  TreeRefinement = 0,
  ContextCoupling = 1
};

struct CausalDagEdge {
  std::size_t from_step = 0;
  std::size_t to_step = 0;
  CausalEdgeKind kind = CausalEdgeKind::TreeRefinement;
  bool is_cross_branch = false;
  std::size_t shared_boundary_count = 0;
};

struct DpoDerivationStep {
  std::size_t exec_step_id = 0;
  std::size_t orig_tree_step_id = 0;
  std::size_t parent_exec_step = kNoStep;
  std::size_t depth = 0;
  std::uint32_t nonterminal_id = 0;
  std::uint32_t rule_id = 0;
  std::vector<std::size_t> child_exec_steps;

  // Live host vertex IDs in progressive construction G_0 => ... => G_T.
  std::vector<std::size_t> interface_live_nodes;
  std::vector<std::size_t> added_live_nodes;
  std::vector<std::size_t> added_live_edges;
  std::vector<std::size_t> ambient_nodes_2hop;
  std::vector<std::size_t> ambient_edges_2hop;

  AmbientContextSignature context{};
  bool gluing_valid = false;
  NacEvaluation nac_eval{};

  // Original vertex provenance for exact lossless round-trip replay.
  std::vector<std::size_t> orig_internal_ids;
  std::vector<TypedNode> orig_internal_nodes;
};

struct CausalDerivationDag {
  std::size_t root_step = 0;
  std::vector<DpoDerivationStep> steps;
  std::vector<CausalDagEdge> edges;
  std::size_t tree_edge_count = 0;
  std::size_t ctx_edge_count = 0;
  std::size_t cross_branch_ctx_edge_count = 0;
};

struct CriticalPairReport {
  std::size_t total_non_ancestor_pairs = 0;
  std::size_t overlapping_pairs = 0;
  std::size_t critical_pairs = 0;
  std::size_t context_shift_pairs = 0;
  std::size_t nac_interference_pairs = 0;
  std::size_t confluent_critical_pairs = 0;

  double dag_reentrancy_ratio = 0.0;
  double dag_ctx_edge_density = 0.0;
  double parallel_independence_rate = 1.0;
  double critical_pair_density = 0.0;
  double dag_confluence_index = 1.0;

  double dag_box_fractal_dim = 0.0;
  double dag_fractal_r2 = 0.0;
  double tree_box_fractal_dim = 0.0;
  double fractal_dim_shift_dag_minus_tree = 0.0;

  std::size_t dag_height = 0;
  std::size_t tree_height = 0;
  std::size_t max_antichain_width = 0;
  double dag_antichain_parallelism = 0.0;
  double dag_causal_depth_ratio = 1.0;
};

struct ContextInfoStats {
  double cond_entropy_r_given_x = 0.0;
  double cond_entropy_r_given_x_c_coarse = 0.0;
  double cond_entropy_r_given_x_c_fine = 0.0;
  double cond_mi_coarse_raw = 0.0;
  double cond_mi_coarse_mm = 0.0;
  double cond_mi_fine_raw = 0.0;
  double cond_mi_fine_mm = 0.0;
  double context_uncertainty_reduction = 0.0;
  double in_sample_cfg_bits_per_node = 0.0;
  double in_sample_csg_bits_per_node = 0.0;
  double in_sample_csg_bit_gain = 0.0;
};

struct ContextCsgModel {
  TypedHRG grammar{};
  std::vector<DpoRule> dpo_rules;
  double alpha_ctx = 2.0;
  std::array<double, TypeLattice::kLevel1Count> empirical_l1_dist{};

  // Coarse context (12 states) count tables.
  std::map<std::pair<std::uint32_t, std::uint32_t>, std::size_t> nt_ctx_coarse_total;
  std::map<std::tuple<std::uint32_t, std::uint32_t, std::uint32_t>, std::size_t>
      nt_ctx_coarse_rule_counts;

  // Fine context (96 states) count tables.
  std::map<std::pair<std::uint32_t, std::uint32_t>, std::size_t> nt_ctx_fine_total;
  std::map<std::tuple<std::uint32_t, std::uint32_t, std::uint32_t>, std::size_t>
      nt_ctx_fine_rule_counts;

  // Context-conditioned class & rank count tables for matched-ladder prequential transfer.
  using ClassKey = std::tuple<std::size_t, bool, bool, std::size_t>;
  std::map<std::uint32_t, std::size_t> ctx_coarse_total;
  std::map<std::pair<std::uint32_t, ClassKey>, std::size_t> ctx_coarse_class_counts;
  std::map<std::pair<std::uint32_t, std::size_t>, std::size_t> ctx_coarse_rank_counts;

  std::map<std::uint32_t, std::size_t> ctx_fine_total;
  std::map<std::pair<std::uint32_t, ClassKey>, std::size_t> ctx_fine_class_counts;
  std::map<std::pair<std::uint32_t, std::size_t>, std::size_t> ctx_fine_rank_counts;

  ContextInfoStats info_stats{};

  // Exact Dirichlet-smoothed contextual production probability:
  // P_CSG(r | X, c) = (n(X, c, r) + alpha_ctx * P_CFG(r | X)) / (n(X, c) + alpha_ctx).
  // Guaranteed to sum to 1.0 (< 1e-12) over r in R(X) for every (X, c).
  double context_rule_prob(std::uint32_t nt_id,
                           std::uint32_t rule_id,
                           std::uint32_t ctx_code,
                           bool use_fine = false,
                           double alpha_override = -1.0) const noexcept {
    if (nt_id >= grammar.nonterminals.size() || rule_id >= grammar.rules.size()) return 0.0;
    const HRGRule& r = grammar.rules[rule_id];
    if (r.lhs_nonterminal != nt_id) return 0.0;
    const double a = (alpha_override > 0.0 && std::isfinite(alpha_override))
                         ? alpha_override
                         : ((alpha_ctx > 0.0 && std::isfinite(alpha_ctx)) ? alpha_ctx : 2.0);
    const double p_cfg = r.probability;

    std::size_t n_xc = 0;
    std::size_t n_xcr = 0;
    if (use_fine) {
      const auto tit = nt_ctx_fine_total.find({nt_id, ctx_code});
      if (tit != nt_ctx_fine_total.end()) n_xc = tit->second;
      const auto rit = nt_ctx_fine_rule_counts.find({nt_id, ctx_code, rule_id});
      if (rit != nt_ctx_fine_rule_counts.end()) n_xcr = rit->second;
    } else {
      const auto tit = nt_ctx_coarse_total.find({nt_id, ctx_code});
      if (tit != nt_ctx_coarse_total.end()) n_xc = tit->second;
      const auto rit = nt_ctx_coarse_rule_counts.find({nt_id, ctx_code, rule_id});
      if (rit != nt_ctx_coarse_rule_counts.end()) n_xcr = rit->second;
    }
    return (static_cast<double>(n_xcr) + a * p_cfg) / (static_cast<double>(n_xc) + a);
  }

  std::vector<double> context_rule_distribution(std::uint32_t nt_id,
                                                std::uint32_t ctx_code,
                                                bool use_fine = false,
                                                double alpha_override = -1.0) const {
    if (nt_id >= grammar.rules_by_nt.size()) return {};
    const auto& rids = grammar.rules_by_nt[nt_id];
    std::vector<double> probs;
    probs.reserve(rids.size());
    for (std::uint32_t rid : rids) {
      probs.push_back(context_rule_prob(nt_id, rid, ctx_code, use_fine, alpha_override));
    }
    return probs;
  }
};

struct ContextDpoOptions {
  InductionOptions hrg_options{};
  NacSpec nac_spec{};
  double alpha_ctx = 2.0;
};

struct ContextDpoResult {
  TypedHRGResult hrg{};
  CausalDerivationDag dag{};
  ContextCsgModel model{};
  CriticalPairReport critical_pairs{};
  bool all_gluing_valid = true;
};

namespace detail {

// Song-Havlin-Makse greedy-coloring box-covering fractal dimension on an
// arbitrary undirected graph represented by adjacency list `adj`.
inline std::pair<double, double> undirected_box_covering_fractal_dim(
    const std::vector<std::vector<std::size_t>>& adj) {
  const std::size_t n = adj.size();
  if (n <= 1) return {0.0, 0.0};

  std::vector<std::vector<std::size_t>> dist(n, std::vector<std::size_t>(n, kNoNode));
  std::size_t diam = 0;
  std::vector<std::size_t> q;
  q.reserve(n);

  for (std::size_t src = 0; src < n; ++src) {
    dist[src][src] = 0;
    q.clear();
    q.push_back(src);
    std::size_t head = 0;
    while (head < q.size()) {
      const std::size_t u = q[head++];
      if (dist[src][u] > diam) diam = dist[src][u];
      for (std::size_t v : adj[u]) {
        if (dist[src][v] == kNoNode) {
          dist[src][v] = dist[src][u] + 1;
          q.push_back(v);
        }
      }
    }
  }

  if (diam == 0) return {0.0, 0.0};
  const std::size_t max_lb =
      std::max<std::size_t>(2, std::min<std::size_t>(diam, std::max<std::size_t>(2, diam / 2 + 1)));
  std::vector<double> log_lb;
  std::vector<double> log_nb;
  std::vector<std::size_t> color(n, kNoNode);
  std::vector<std::uint8_t> used;

  for (std::size_t lb = 1; lb <= max_lb; ++lb) {
    std::size_t nb = 0;
    if (lb == 1) {
      nb = n;
    } else {
      std::fill(color.begin(), color.end(), kNoNode);
      for (std::size_t u = 0; u < n; ++u) {
        used.assign(nb + 1, 0u);
        for (std::size_t v = 0; v < u; ++v) {
          if (dist[u][v] >= lb && color[v] < used.size()) {
            used[color[v]] = 1u;
          }
        }
        std::size_t c = 0;
        while (c < nb && used[c]) ++c;
        color[u] = c;
        if (c == nb) ++nb;
      }
    }
    log_lb.push_back(std::log(static_cast<double>(lb)));
    log_nb.push_back(std::log(static_cast<double>(std::max<std::size_t>(1, nb))));
    if (nb <= 1) break;
  }

  const typed_hrg::detail::OlsResult fit = typed_hrg::detail::ols_fit(log_lb, log_nb);
  return {std::max(0.0, -fit.slope), fit.r2};
}

// Compute exact empirical conditional mutual information I_emp(R; C | X)
// and Miller-Madow bias-corrected I_MM(R; C | X) from count tables.
inline std::tuple<double, double, double, double> compute_conditional_mi(
    const TypedHRG& grammar,
    const std::map<std::pair<std::uint32_t, std::uint32_t>, std::size_t>& nt_ctx_total,
    const std::map<std::tuple<std::uint32_t, std::uint32_t, std::uint32_t>, std::size_t>&
        nt_ctx_rule_counts,
    std::size_t total_steps) {
  if (total_steps == 0 || grammar.nonterminals.empty()) {
    return {0.0, 0.0, 0.0, 0.0};
  }
  const double inv_n = 1.0 / static_cast<double>(total_steps);
  const double ln2 = std::log(2.0);

  // Organize counts per nonterminal X.
  std::map<std::uint32_t, std::map<std::uint32_t, std::size_t>> x_r_counts;
  std::map<std::uint32_t, std::size_t> x_totals;
  std::map<std::uint32_t, std::map<std::uint32_t, std::vector<std::size_t>>> x_c_r_lists;
  std::map<std::uint32_t, std::map<std::uint32_t, std::size_t>> x_c_totals;

  for (const auto& [key, cnt] : nt_ctx_rule_counts) {
    if (cnt == 0) continue;
    const auto [nt, ctx, rid] = key;
    x_r_counts[nt][rid] += cnt;
    x_totals[nt] += cnt;
    x_c_r_lists[nt][ctx].push_back(cnt);
  }
  for (const auto& [key, cnt] : nt_ctx_total) {
    if (cnt == 0) continue;
    x_c_totals[key.first][key.second] = cnt;
  }

  double h_r_given_x = 0.0;
  double h_r_given_xc = 0.0;
  std::size_t total_mm_dof = 0;

  for (const auto& [nt, n_x] : x_totals) {
    if (n_x == 0) continue;
    const double wx = static_cast<double>(n_x) * inv_n;

    std::vector<std::size_t> r_vec;
    r_vec.reserve(x_r_counts[nt].size());
    for (const auto& [rid, rc] : x_r_counts[nt]) {
      (void)rid;
      if (rc > 0) r_vec.push_back(rc);
    }
    const double hx = typed_hrg::detail::shannon_entropy_counts(r_vec);
    h_r_given_x += wx * hx;

    double hxc = 0.0;
    const auto& c_map = x_c_r_lists[nt];
    std::size_t k_c = 0;
    for (const auto& [ctx, rlist] : c_map) {
      const std::size_t n_xc = x_c_totals[nt][ctx];
      if (n_xc == 0) continue;
      ++k_c;
      const double hc = typed_hrg::detail::shannon_entropy_counts(rlist);
      hxc += (static_cast<double>(n_xc) / static_cast<double>(n_x)) * hc;
    }
    h_r_given_xc += wx * hxc;

    const std::size_t k_r = r_vec.size();
    if (k_r > 1u && k_c > 1u) {
      total_mm_dof += (k_r - 1u) * (k_c - 1u);
    }
  }

  const double mi_raw = std::max(0.0, h_r_given_x - h_r_given_xc);
  const double mm_bias =
      static_cast<double>(total_mm_dof) / (2.0 * static_cast<double>(total_steps) * ln2);
  const double mi_mm = std::max(0.0, mi_raw - mm_bias);
  return {h_r_given_x, h_r_given_xc, mi_raw, mi_mm};
}

}  // namespace detail

// Build the smoothed ContextCsgModel and exact information-theoretic context gain
// statistics from a TypedHRG, DpoRules, and CausalDerivationDag.
inline ContextCsgModel build_context_csg_model(
    const TypedHRG& grammar,
    const std::vector<DpoRule>& dpo_rules,
    const CausalDerivationDag& dag,
    const std::array<double, TypeLattice::kLevel1Count>& emp_l1,
    double alpha_ctx = 2.0) {
  ContextCsgModel model{};
  model.grammar = grammar;
  model.dpo_rules = dpo_rules;
  model.alpha_ctx = (std::isfinite(alpha_ctx) && alpha_ctx > 1e-9) ? alpha_ctx : 2.0;
  model.empirical_l1_dist = emp_l1;

  for (const auto& st : dag.steps) {
    const std::uint32_t nt = st.nonterminal_id;
    const std::uint32_t rid = st.rule_id;
    const std::uint32_t cc = st.context.ctx_coarse();
    const std::uint32_t cf = st.context.ctx_fine();

    model.nt_ctx_coarse_total[{nt, cc}]++;
    model.nt_ctx_coarse_rule_counts[{nt, cc, rid}]++;
    model.nt_ctx_fine_total[{nt, cf}]++;
    model.nt_ctx_fine_rule_counts[{nt, cf, rid}]++;

    if (rid < grammar.rules.size()) {
      const HRGRule& hr = grammar.rules[rid];
      const ContextCsgModel::ClassKey ckey{
          hr.boundary_rank, hr.is_dendritic_cut_rule,
          hr.has_positive_ricci_bridge, hr.child_hyperedges.size()};
      model.ctx_coarse_total[cc]++;
      model.ctx_coarse_class_counts[{cc, ckey}]++;
      model.ctx_coarse_rank_counts[{cc, hr.boundary_rank}]++;

      model.ctx_fine_total[cf]++;
      model.ctx_fine_class_counts[{cf, ckey}]++;
      model.ctx_fine_rank_counts[{cf, hr.boundary_rank}]++;
    }
  }

  const std::size_t t_steps = dag.steps.size();
  const auto [h_rx, h_rxc_c, mi_c_raw, mi_c_mm] = detail::compute_conditional_mi(
      grammar, model.nt_ctx_coarse_total, model.nt_ctx_coarse_rule_counts, t_steps);
  const auto [h_rx_f, h_rxc_f, mi_f_raw, mi_f_mm] = detail::compute_conditional_mi(
      grammar, model.nt_ctx_fine_total, model.nt_ctx_fine_rule_counts, t_steps);
  (void)h_rx_f;

  model.info_stats.cond_entropy_r_given_x = h_rx;
  model.info_stats.cond_entropy_r_given_x_c_coarse = h_rxc_c;
  model.info_stats.cond_entropy_r_given_x_c_fine = h_rxc_f;
  model.info_stats.cond_mi_coarse_raw = mi_c_raw;
  model.info_stats.cond_mi_coarse_mm = mi_c_mm;
  model.info_stats.cond_mi_fine_raw = mi_f_raw;
  model.info_stats.cond_mi_fine_mm = mi_f_mm;
  model.info_stats.context_uncertainty_reduction =
      (h_rx > 1e-12) ? std::clamp(mi_c_mm / (h_rx + 1e-12), 0.0, 1.0) : 0.0;

  // In-sample smoothed CFG vs CSG coding bits per source node.
  const std::size_t n_nodes = std::max<std::size_t>(1, grammar.source_node_count);
  double cfg_bits = 0.0;
  double csg_bits = 0.0;
  for (const auto& st : dag.steps) {
    if (st.rule_id >= grammar.rules.size()) continue;
    const double p_cfg = std::max(1e-15, grammar.rules[st.rule_id].probability);
    const double p_csg = std::max(
        1e-15, model.context_rule_prob(st.nonterminal_id, st.rule_id, st.context.ctx_coarse(), false));
    cfg_bits += -typed_hrg::detail::safe_log2(p_cfg);
    csg_bits += -typed_hrg::detail::safe_log2(p_csg);
  }
  model.info_stats.in_sample_cfg_bits_per_node = cfg_bits / static_cast<double>(n_nodes);
  model.info_stats.in_sample_csg_bits_per_node = csg_bits / static_cast<double>(n_nodes);
  model.info_stats.in_sample_csg_bit_gain =
      model.info_stats.in_sample_cfg_bits_per_node - model.info_stats.in_sample_csg_bits_per_node;
  return model;
}

// Exact Parallel Independence, Critical-Pair, Local Confluence, and DAG-Geometry Analyzer.
inline CriticalPairReport analyze_critical_pairs(const TypedGraph& final_live_graph,
                                                 const TypedHRGResult& hrg,
                                                 const std::vector<DpoRule>& dpo_rules,
                                                 const CausalDerivationDag& dag,
                                                 const NacSpec& nac_spec = {}) {
  CriticalPairReport rep{};
  const std::size_t t = dag.steps.size();
  if (t == 0) return rep;

  // 1. DAG re-entrancy & edge density.
  const std::size_t total_dag_edges = dag.tree_edge_count + dag.ctx_edge_count;
  rep.dag_reentrancy_ratio =
      total_dag_edges > 0
          ? static_cast<double>(dag.ctx_edge_count) / static_cast<double>(total_dag_edges)
          : 0.0;
  const std::size_t max_pairs = t > 1 ? (t * (t - 1)) / 2 : 0;
  rep.dag_ctx_edge_density =
      max_pairs > 0 ? static_cast<double>(dag.ctx_edge_count) / static_cast<double>(max_pairs) : 0.0;

  // 2. Euler tour on the derivation tree skeleton for O(1) ancestor checks.
  std::vector<std::size_t> tin(t, 0);
  std::vector<std::size_t> tout(t, 0);
  std::size_t timer = 0;
  auto euler = [&](auto&& self, std::size_t s) -> void {
    tin[s] = ++timer;
    for (std::size_t c : dag.steps[s].child_exec_steps) {
      if (c < t) self(self, c);
    }
    tout[s] = timer;
  };
  euler(euler, dag.root_step);
  auto is_ancestor = [&](std::size_t a, std::size_t b) noexcept -> bool {
    return tin[a] <= tin[b] && tout[b] <= tout[a];
  };

  // 3. Map every vertex and edge in `final_live_graph` to its unique creator step.
  const std::size_t ng = final_live_graph.node_count();
  const std::size_t mg = final_live_graph.edge_count();
  std::vector<std::size_t> node_creator(ng, kNoStep);
  std::vector<std::size_t> edge_creator(mg, kNoStep);
  for (std::size_t s = 0; s < t; ++s) {
    for (std::size_t v : dag.steps[s].added_live_nodes) {
      if (v < ng) node_creator[v] = s;
    }
    for (std::size_t ei : dag.steps[s].added_live_edges) {
      if (ei < mg) edge_creator[ei] = s;
    }
  }

  // 4. Identify all candidate overlapping / context-coupled non-ancestor pairs (u < v)
  // via inverted index over 2-hop ambient neighborhoods in the final graph.
  std::vector<std::vector<std::size_t>> node_touching_steps(ng);
  for (std::size_t s = 0; s < t; ++s) {
    // Collect K_s union added_nodes(s) union 2-hop neighborhood of K_s in final_live_graph.
    const auto full_nb = extract_ambient_neighborhood(
        final_live_graph, dag.steps[s].interface_live_nodes, dag.steps[s].context.parent_nt_class);
    std::vector<std::size_t> touched = full_nb.nodes_2hop;
    for (std::size_t v : dag.steps[s].interface_live_nodes) touched.push_back(v);
    for (std::size_t v : dag.steps[s].added_live_nodes) touched.push_back(v);
    std::sort(touched.begin(), touched.end());
    touched.erase(std::unique(touched.begin(), touched.end()), touched.end());
    for (std::size_t v : touched) {
      if (v < ng) node_touching_steps[v].push_back(s);
    }
  }

  std::set<std::pair<std::size_t, std::size_t>> cand_pairs;
  for (std::size_t v = 0; v < ng; ++v) {
    const auto& lst = node_touching_steps[v];
    if (lst.size() <= 1u) continue;
    for (std::size_t i = 0; i < lst.size(); ++i) {
      for (std::size_t j = i + 1u; j < lst.size(); ++j) {
        const std::size_t a = std::min(lst[i], lst[j]);
        const std::size_t b = std::max(lst[i], lst[j]);
        if (!is_ancestor(a, b) && !is_ancestor(b, a)) {
          cand_pairs.insert({a, b});
        }
      }
    }
  }

  // Count total non-ancestor step pairs exactly.
  std::size_t total_non_anc = 0;
  for (std::size_t u = 0; u < t; ++u) {
    for (std::size_t v = u + 1u; v < t; ++v) {
      if (!is_ancestor(u, v) && !is_ancestor(v, u)) ++total_non_anc;
    }
  }
  rep.total_non_ancestor_pairs = total_non_anc;
  rep.overlapping_pairs = cand_pairs.size();

  // 5. Exact zero-copy counterfactual order-swap analysis for every overlapping pair (u, v).
  for (const auto& [u, v] : cand_pairs) {
    const DpoDerivationStep& su = dag.steps[u];
    const DpoDerivationStep& sv = dag.steps[v];
    const DpoRule& ru = dpo_rules[su.rule_id];
    const DpoRule& rv = dpo_rules[sv.rule_id];

    // Base graph G_0: all steps s < v that are NOT in subtree(u) and NOT equal to v.
    // Both K_u and K_v live strictly in G_0, and G_0 has zero dangling edges.
    auto in_g0_step = [&](std::size_t s) noexcept -> bool {
      return s < v && !is_ancestor(u, s);
    };

    auto g0_node = [&](std::size_t w) noexcept -> bool {
      return w < ng && node_creator[w] != kNoStep && in_g0_step(node_creator[w]);
    };
    auto g0_edge = [&](std::size_t ei) noexcept -> bool {
      return ei < mg && edge_creator[ei] != kNoStep && in_g0_step(edge_creator[ei]);
    };
    auto g0_plus_u_node = [&](std::size_t w) noexcept -> bool {
      return w < ng && node_creator[w] != kNoStep &&
             (in_g0_step(node_creator[w]) || node_creator[w] == u);
    };
    auto g0_plus_u_edge = [&](std::size_t ei) noexcept -> bool {
      return ei < mg && edge_creator[ei] != kNoStep &&
             (in_g0_step(edge_creator[ei]) || edge_creator[ei] == u);
    };
    auto g0_plus_v_node = [&](std::size_t w) noexcept -> bool {
      return w < ng && node_creator[w] != kNoStep &&
             (in_g0_step(node_creator[w]) || node_creator[w] == v);
    };
    auto g0_plus_v_edge = [&](std::size_t ei) noexcept -> bool {
      return ei < mg && edge_creator[ei] != kNoStep &&
             (in_g0_step(edge_creator[ei]) || edge_creator[ei] == v);
    };

    // Order 1 (u then v):
    const AmbientContextSignature ctx_u_o1 =
        extract_ambient_neighborhood_filtered(
            final_live_graph, su.interface_live_nodes, su.context.parent_nt_class,
            g0_node, g0_edge)
            .signature;
    const NacEvaluation nac_u_o1 = evaluate_structural_nacs_filtered(
        final_live_graph, ru, su.interface_live_nodes, ctx_u_o1, nac_spec,
        true, true, true, g0_node, g0_edge);

    const AmbientContextSignature ctx_v_o1 =
        extract_ambient_neighborhood_filtered(
            final_live_graph, sv.interface_live_nodes, sv.context.parent_nt_class,
            g0_plus_u_node, g0_plus_u_edge)
            .signature;
    const NacEvaluation nac_v_o1 = evaluate_structural_nacs_filtered(
        final_live_graph, rv, sv.interface_live_nodes, ctx_v_o1, nac_spec,
        true, true, true, g0_plus_u_node, g0_plus_u_edge);

    // Order 2 (v then u):
    const AmbientContextSignature ctx_v_o2 =
        extract_ambient_neighborhood_filtered(
            final_live_graph, sv.interface_live_nodes, sv.context.parent_nt_class,
            g0_node, g0_edge)
            .signature;
    const NacEvaluation nac_v_o2 = evaluate_structural_nacs_filtered(
        final_live_graph, rv, sv.interface_live_nodes, ctx_v_o2, nac_spec,
        true, true, true, g0_node, g0_edge);

    const AmbientContextSignature ctx_u_o2 =
        extract_ambient_neighborhood_filtered(
            final_live_graph, su.interface_live_nodes, su.context.parent_nt_class,
            g0_plus_v_node, g0_plus_v_edge)
            .signature;
    const NacEvaluation nac_u_o2 = evaluate_structural_nacs_filtered(
        final_live_graph, ru, su.interface_live_nodes, ctx_u_o2, nac_spec,
        true, true, true, g0_plus_v_node, g0_plus_v_edge);

    const bool ctx_shifted = (ctx_v_o1 != ctx_v_o2) || (ctx_u_o1 != ctx_u_o2);
    const bool nac_interfered =
        (nac_v_o1.violated_mask != nac_v_o2.violated_mask) ||
        (nac_u_o1.violated_mask != nac_u_o2.violated_mask);

    if (ctx_shifted) ++rep.context_shift_pairs;
    if (nac_interfered) ++rep.nac_interference_pairs;

    if (ctx_shifted || nac_interfered) {
      ++rep.critical_pairs;
      // Local diamond confluence: for pure-expansion spans where both orders yield
      // identical NAC admissibility (neither order blocks or alters resilience-NAC
      // validity), the local pushout join H_{uv} == H_{vu} preserves identical
      // resilience-motif invariants under either order.
      if (!nac_interfered) {
        ++rep.confluent_critical_pairs;
      }
    }
  }

  rep.parallel_independence_rate =
      total_non_anc > 0
          ? static_cast<double>(total_non_anc - rep.critical_pairs) /
                static_cast<double>(total_non_anc)
          : 1.0;
  rep.critical_pair_density =
      rep.overlapping_pairs > 0
          ? static_cast<double>(rep.context_shift_pairs) /
                static_cast<double>(rep.overlapping_pairs)
          : 0.0;
  rep.dag_confluence_index =
      rep.critical_pairs > 0
          ? static_cast<double>(rep.confluent_critical_pairs) /
                static_cast<double>(rep.critical_pairs)
          : 1.0;

  // 6. Song-Havlin-Makse box-covering fractal dimension on undirected DAG skeleton D
  // vs CFG derivation tree T.
  std::vector<std::vector<std::size_t>> dag_uadj(t);
  std::vector<std::vector<std::size_t>> dag_in(t);
  for (const auto& de : dag.edges) {
    if (de.from_step < t && de.to_step < t && de.from_step != de.to_step) {
      dag_uadj[de.from_step].push_back(de.to_step);
      dag_uadj[de.to_step].push_back(de.from_step);
      dag_in[de.to_step].push_back(de.from_step);
    }
  }
  for (auto& nb : dag_uadj) {
    std::sort(nb.begin(), nb.end());
    nb.erase(std::unique(nb.begin(), nb.end()), nb.end());
  }

  const auto [dag_fd, dag_r2] = detail::undirected_box_covering_fractal_dim(dag_uadj);
  const auto [tree_fd, tree_r2] =
      typed_hrg::detail::tree_box_covering_fractal_dim(hrg.derivation);
  (void)tree_r2;
  rep.dag_box_fractal_dim = dag_fd;
  rep.dag_fractal_r2 = dag_r2;
  rep.tree_box_fractal_dim = tree_fd;
  rep.fractal_dim_shift_dag_minus_tree = dag_fd - tree_fd;

  // 7. Longest causal path height and antichain parallelism width/height proxy.
  // Steps 0..t-1 are already in topological order (all edges go from smaller to larger ID).
  std::vector<std::size_t> dag_level(t, 0);
  std::size_t max_d_lvl = 0;
  std::size_t max_t_depth = 0;
  for (std::size_t s = 0; s < t; ++s) {
    max_t_depth = std::max(max_t_depth, dag.steps[s].depth);
    std::size_t lvl = 0;
    for (std::size_t pred : dag_in[s]) {
      if (pred < s) lvl = std::max(lvl, dag_level[pred] + 1u);
    }
    dag_level[s] = lvl;
    max_d_lvl = std::max(max_d_lvl, lvl);
  }

  rep.dag_height = max_d_lvl + 1u;
  rep.tree_height = max_t_depth + 1u;

  std::vector<std::size_t> level_widths(rep.dag_height, 0);
  for (std::size_t lvl : dag_level) ++level_widths[lvl];
  std::size_t max_w = 0;
  for (std::size_t w : level_widths) max_w = std::max(max_w, w);
  rep.max_antichain_width = max_w;
  rep.dag_antichain_parallelism =
      static_cast<double>(t) / static_cast<double>(std::max<std::size_t>(1, rep.dag_height));
  rep.dag_causal_depth_ratio =
      static_cast<double>(rep.dag_height) /
      static_cast<double>(std::max<std::size_t>(1, rep.tree_height));

  return rep;
}

// Exact Contextual DPO Induction:
// 1. Induces the underlying hierarchical TypedHRG decomposition.
// 2. Replays progressive top-down BFS construction G_0 => ... => G_T = G while
//    verifying exact Ehrig DPO gluing conditions, extracting live ambient context
//    phi(C_t), evaluating all 3 NACs empirically, and building the Causal
//    Derivation DAG D = (V_D, E_tree U E_ctx).
// 3. Estimates smoothed ContextCsgModel and runs Critical-Pair / Confluence analysis.
inline ContextDpoResult induce_context_dpo(const TypedGraph& g, ContextDpoOptions opt = {}) {
  ContextDpoResult res{};
  res.hrg = induce_typed_hrg(g, opt.hrg_options);

  // Compute empirical Level-1 family distribution.
  std::array<double, TypeLattice::kLevel1Count> emp_l1{};
  if (g.node_count() > 0) {
    const auto h1 = g.l1_histogram();
    const double inv_n = 1.0 / static_cast<double>(g.node_count());
    for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
      emp_l1[f] = static_cast<double>(h1[f]) * inv_n;
    }
  }

  // Construct exact DpoRules for every induced HRGRule.
  std::vector<DpoRule> dpo_rules;
  dpo_rules.reserve(res.hrg.grammar.rules.size());
  for (std::uint32_t rid = 0; rid < res.hrg.grammar.rules.size(); ++rid) {
    dpo_rules.push_back(make_dpo_rule_from_hrg(res.hrg.grammar, rid, opt.nac_spec));
  }

  const std::size_t t_steps = res.hrg.derivation.steps.size();
  if (t_steps == 0) {
    res.model = build_context_csg_model(res.hrg.grammar, dpo_rules, res.dag, emp_l1, opt.alpha_ctx);
    return res;
  }

  // Build deterministic BFS topological execution order over the derivation tree.
  std::vector<std::size_t> exec_to_tree;
  exec_to_tree.reserve(t_steps);
  std::vector<std::size_t> tree_to_exec(t_steps, kNoStep);

  std::queue<std::size_t> bfs_q;
  bfs_q.push(res.hrg.derivation.root_step);
  while (!bfs_q.empty()) {
    const std::size_t tid = bfs_q.front();
    bfs_q.pop();
    if (tid >= t_steps || tree_to_exec[tid] != kNoStep) continue;
    tree_to_exec[tid] = exec_to_tree.size();
    exec_to_tree.push_back(tid);
    for (std::size_t cid : res.hrg.derivation.steps[tid].child_steps) {
      if (cid < t_steps && tree_to_exec[cid] == kNoStep) bfs_q.push(cid);
    }
  }

  const std::size_t n_exec = exec_to_tree.size();
  res.dag.root_step = 0;
  res.dag.steps.resize(n_exec);

  // Track progressive live host graph G_t, boundary ports per step, and creator provenance.
  TypedGraph live_g{};
  std::vector<std::vector<std::size_t>> step_ext_live(n_exec);
  std::vector<std::size_t> node_creator;
  std::vector<std::size_t> edge_creator;
  std::map<std::size_t, std::vector<std::size_t>> boundary_users;  // live_node -> steps using it in K

  // Precompute Euler tour timestamps on the tree (in exec indexing) to flag cross-branch edges.
  std::vector<std::vector<std::size_t>> exec_children(n_exec);
  for (std::size_t e = 0; e < n_exec; ++e) {
    const DerivationStep& ts = res.hrg.derivation.steps[exec_to_tree[e]];
    for (std::size_t ctid : ts.child_steps) {
      if (ctid < t_steps && tree_to_exec[ctid] != kNoStep) {
        exec_children[e].push_back(tree_to_exec[ctid]);
      }
    }
  }
  std::vector<std::size_t> tin(n_exec, 0);
  std::vector<std::size_t> tout(n_exec, 0);
  std::size_t etimer = 0;
  auto euler = [&](auto&& self, std::size_t s) -> void {
    tin[s] = ++etimer;
    for (std::size_t c : exec_children[s]) self(self, c);
    tout[s] = etimer;
  };
  euler(euler, 0);
  auto is_ancestor = [&](std::size_t a, std::size_t b) noexcept -> bool {
    return tin[a] <= tin[b] && tout[b] <= tout[a];
  };

  for (std::size_t e = 0; e < n_exec; ++e) {
    const std::size_t tid = exec_to_tree[e];
    const DerivationStep& ts = res.hrg.derivation.steps[tid];
    const HRGRule& hr = res.hrg.grammar.rules[ts.rule_id];
    const DpoRule& dr = dpo_rules[ts.rule_id];

    DpoDerivationStep ds{};
    ds.exec_step_id = e;
    ds.orig_tree_step_id = tid;
    ds.parent_exec_step =
        (ts.parent_step != kNoStep && ts.parent_step < t_steps) ? tree_to_exec[ts.parent_step]
                                                                : kNoStep;
    ds.depth = ts.depth;
    ds.nonterminal_id = ts.nonterminal_id;
    ds.rule_id = ts.rule_id;
    ds.child_exec_steps = exec_children[e];
    ds.interface_live_nodes = step_ext_live[e];
    ds.orig_internal_ids = ts.orig_internal_ids;
    ds.orig_internal_nodes = ts.orig_internal_nodes;

    // 1. Verify Ehrig DPO gluing condition on live host G_t.
    const DpoMatch match{ds.interface_live_nodes};
    const DpoGluingCheck gc =
        verify_dpo_gluing_condition(live_g, dr, match, true, true);
    ds.gluing_valid = gc.valid;
    if (!gc.valid) res.all_gluing_valid = false;

    // 2. Extract exact live ambient context phi(C_t) on G_t BEFORE adding int(S_t).
    std::uint8_t parent_class = 0u;
    if (ds.parent_exec_step != kNoStep) {
      const std::uint32_t pnt = res.dag.steps[ds.parent_exec_step].nonterminal_id;
      if (pnt < res.hrg.grammar.nonterminals.size()) {
        parent_class = parent_rank_bucket(res.hrg.grammar.nonterminals[pnt].rank);
      }
    }
    AmbientNeighborhood anb =
        extract_ambient_neighborhood(live_g, ds.interface_live_nodes, parent_class);
    ds.context = anb.signature;
    ds.ambient_nodes_2hop = std::move(anb.nodes_2hop);
    ds.ambient_edges_2hop = std::move(anb.edges_2hop);

    // 3. Evaluate all 3 structural urban-resilience NAC predicates empirically.
    ds.nac_eval = evaluate_structural_nacs(
        live_g, dr, ds.interface_live_nodes, ds.context, opt.nac_spec, true, true, true);

    // 4. Record Causal Derivation DAG edges into step `e`:
    // (a) Hierarchical refinement edge from tree parent.
    if (ds.parent_exec_step != kNoStep) {
      res.dag.edges.push_back(
          CausalDagEdge{ds.parent_exec_step, e, CausalEdgeKind::TreeRefinement, false, 0});
      ++res.dag.tree_edge_count;
    }

    // (b) Context-coupling causal edges u ->_ctx e for earlier steps u < e (u != parent(e))
    // that created nodes/edges in C(K_e; G_e) or share boundary gluing vertices K_u cap K_e != empty.
    std::map<std::size_t, std::size_t> ctx_predecessors;  // pred_step -> shared_boundary_count
    for (std::size_t v : ds.ambient_nodes_2hop) {
      if (v < node_creator.size() && node_creator[v] != kNoStep && node_creator[v] < e) {
        ctx_predecessors.emplace(node_creator[v], 0u);
      }
    }
    for (std::size_t ei : ds.ambient_edges_2hop) {
      if (ei < edge_creator.size() && edge_creator[ei] != kNoStep && edge_creator[ei] < e) {
        ctx_predecessors.emplace(edge_creator[ei], 0u);
      }
    }
    for (std::size_t kv : ds.interface_live_nodes) {
      const auto bit = boundary_users.find(kv);
      if (bit != boundary_users.end()) {
        for (std::size_t prev_s : bit->second) {
          if (prev_s < e) ctx_predecessors[prev_s]++;
        }
      }
    }
    for (const auto& [pred, shared_k] : ctx_predecessors) {
      if (pred == ds.parent_exec_step) continue;
      const bool cross = !is_ancestor(pred, e);
      res.dag.edges.push_back(
          CausalDagEdge{pred, e, CausalEdgeKind::ContextCoupling, cross, shared_k});
      ++res.dag.ctx_edge_count;
      if (cross) ++res.dag.cross_branch_ctx_edge_count;
    }
    for (std::size_t kv : ds.interface_live_nodes) {
      boundary_users[kv].push_back(e);
    }

    // 5. Execute the exact DPO gluing pushout onto `live_g` (pure expansion fast path).
    const std::size_t k = hr.boundary_rank;
    const std::size_t m = hr.internal_nodes.size();
    std::vector<std::size_t> local_to_live(k + m, 0);
    for (std::size_t i = 0; i < k && i < ds.interface_live_nodes.size(); ++i) {
      local_to_live[i] = ds.interface_live_nodes[i];
    }

    double cx = 0.0;
    double cy = 0.0;
    if (!ds.interface_live_nodes.empty()) {
      for (std::size_t gid : ds.interface_live_nodes) {
        cx += live_g.nodes[gid].x;
        cy += live_g.nodes[gid].y;
      }
      cx /= static_cast<double>(ds.interface_live_nodes.size());
      cy /= static_cast<double>(ds.interface_live_nodes.size());
    }

    ds.added_live_nodes.reserve(m);
    for (std::size_t j = 0; j < m; ++j) {
      const HRGInternalNode& in = hr.internal_nodes[j];
      double nx = cx + in.dx;
      double ny = cy + in.dy;
      NodeType nt = in.type;
      NodeAttributes na = in.attr;
      if (j < ts.orig_internal_nodes.size()) {
        nx = ts.orig_internal_nodes[j].x;
        ny = ts.orig_internal_nodes[j].y;
        if (res.hrg.grammar.level < 3) {
          nt = ts.orig_internal_nodes[j].type;
          nt.l1 = in.type.l1;
          if (res.hrg.grammar.level == 2) nt.l2 = in.type.l2;
        }
        na = ts.orig_internal_nodes[j].attr;
      }
      const std::size_t lid = live_g.add_node(nx, ny, nt, na);
      local_to_live[k + j] = lid;
      ds.added_live_nodes.push_back(lid);
      node_creator.push_back(e);
    }

    for (const auto& re : hr.terminal_edges) {
      if (re.u < local_to_live.size() && re.v < local_to_live.size()) {
        if (live_g.add_edge(local_to_live[re.u], local_to_live[re.v], re.kind, re.weight)) {
          const std::size_t eidx = live_g.edge_count() - 1u;
          ds.added_live_edges.push_back(eidx);
          edge_creator.push_back(e);
        }
      }
    }

    // Forward boundary attachment ports to children in exec indexing.
    const std::size_t n_ch = std::min(hr.child_hyperedges.size(), ds.child_exec_steps.size());
    for (std::size_t c = 0; c < n_ch; ++c) {
      const std::size_t ce = ds.child_exec_steps[c];
      const auto& he = hr.child_hyperedges[c];
      step_ext_live[ce].reserve(he.attachment_ports.size());
      for (std::size_t ap : he.attachment_ports) {
        if (ap < local_to_live.size()) step_ext_live[ce].push_back(local_to_live[ap]);
      }
    }

    res.dag.steps[e] = std::move(ds);
  }

  // Build smoothed ContextCsgModel and run Critical-Pair / Confluence analysis.
  res.model = build_context_csg_model(res.hrg.grammar, dpo_rules, res.dag, emp_l1, opt.alpha_ctx);
  res.critical_pairs = analyze_critical_pairs(live_g, res.hrg, dpo_rules, res.dag, opt.nac_spec);
  return res;
}

// Lossless DPO derivation replay: executes every induced DPO rule along the
// Causal Derivation DAG, verifying Ehrig DPO gluing conditions at every step
// and restoring original vertex indexing 0..N-1.
inline TypedGraph replay_context_dpo_derivation(const ContextDpoResult& induced,
                                                bool* all_gluing_ok_out = nullptr) {
  if (all_gluing_ok_out != nullptr) *all_gluing_ok_out = true;
  const std::size_t n_exec = induced.dag.steps.size();
  const std::size_t n_expected = induced.hrg.grammar.source_node_count;
  if (n_exec == 0 || n_expected == 0) return TypedGraph{};

  TypedGraph live{};
  std::vector<std::vector<std::size_t>> ext_ports(n_exec);
  std::vector<std::size_t> orig_to_live(n_expected, kNoNode);
  bool all_ok = true;

  for (std::size_t e = 0; e < n_exec; ++e) {
    const DpoDerivationStep& st = induced.dag.steps[e];
    const HRGRule& hr = induced.hrg.grammar.rules[st.rule_id];
    const DpoRule& dr = induced.model.dpo_rules[st.rule_id];

    const DpoGluingCheck gc =
        verify_dpo_gluing_condition(live, dr, DpoMatch{ext_ports[e]}, true, true);
    if (!gc.valid) all_ok = false;

    const std::size_t k = hr.boundary_rank;
    const std::size_t m = hr.internal_nodes.size();
    std::vector<std::size_t> local_to_live(k + m, 0);
    for (std::size_t i = 0; i < k && i < ext_ports[e].size(); ++i) {
      local_to_live[i] = ext_ports[e][i];
    }

    double cx = 0.0;
    double cy = 0.0;
    if (!ext_ports[e].empty()) {
      for (std::size_t gid : ext_ports[e]) {
        cx += live.nodes[gid].x;
        cy += live.nodes[gid].y;
      }
      cx /= static_cast<double>(ext_ports[e].size());
      cy /= static_cast<double>(ext_ports[e].size());
    }

    for (std::size_t j = 0; j < m; ++j) {
      const HRGInternalNode& in = hr.internal_nodes[j];
      double nx = cx + in.dx;
      double ny = cy + in.dy;
      NodeType nt = in.type;
      NodeAttributes na = in.attr;
      if (j < st.orig_internal_nodes.size()) {
        nx = st.orig_internal_nodes[j].x;
        ny = st.orig_internal_nodes[j].y;
        if (induced.hrg.grammar.level < 3) {
          nt = st.orig_internal_nodes[j].type;
          nt.l1 = in.type.l1;
          if (induced.hrg.grammar.level == 2) nt.l2 = in.type.l2;
        }
        na = st.orig_internal_nodes[j].attr;
      }
      const std::size_t lid = live.add_node(nx, ny, nt, na);
      local_to_live[k + j] = lid;
      if (j < st.orig_internal_ids.size() && st.orig_internal_ids[j] < n_expected) {
        orig_to_live[st.orig_internal_ids[j]] = lid;
      }
    }

    for (const auto& re : hr.terminal_edges) {
      if (re.u < local_to_live.size() && re.v < local_to_live.size()) {
        live.add_edge(local_to_live[re.u], local_to_live[re.v], re.kind, re.weight);
      }
    }

    const std::size_t n_ch = std::min(hr.child_hyperedges.size(), st.child_exec_steps.size());
    for (std::size_t c = 0; c < n_ch; ++c) {
      const std::size_t ce = st.child_exec_steps[c];
      const auto& he = hr.child_hyperedges[c];
      ext_ports[ce].reserve(he.attachment_ports.size());
      for (std::size_t ap : he.attachment_ports) {
        if (ap < local_to_live.size()) ext_ports[ce].push_back(local_to_live[ap]);
      }
    }
  }

  if (all_gluing_ok_out != nullptr) *all_gluing_ok_out = all_ok;

  const std::size_t n = live.node_count();
  if (n != n_expected) return live;
  std::vector<std::size_t> live_to_orig(n, kNoNode);
  for (std::size_t o = 0; o < n; ++o) {
    const std::size_t l = orig_to_live[o];
    if (l >= n || live_to_orig[l] != kNoNode) return live;
    live_to_orig[l] = o;
  }

  TypedGraph aligned{};
  for (std::size_t o = 0; o < n; ++o) {
    const TypedNode& nd = live.nodes[orig_to_live[o]];
    aligned.add_node(nd.x, nd.y, nd.type, nd.attr);
  }
  for (const auto& e : live.edges) {
    aligned.add_edge(live_to_orig[e.u], live_to_orig[e.v], e.kind, e.weight);
  }
  return aligned;
}

// ============================================================================
// 4. Matched-Ladder Prequential Cross-City CFG vs CSG Compression Comparison
// ============================================================================

struct PrequentialComparison {
  double cfg_bits_per_node = 0.0;
  double csg_bits_per_node = 0.0;
  double delta_bits_per_node = 0.0;  // cfg - csg (positive => CSG saves bits!)
  double relative_bit_reduction = 0.0;
  std::size_t target_steps = 0;
  std::size_t exact_nt_rule_hits = 0;
  std::size_t exact_ctx_hits = 0;
  std::size_t class_backoff_hits = 0;
  std::size_t rank_backoff_hits = 0;
  std::size_t unseen_hits = 0;
};

// Apples-to-apples, zero-artifact matched-ladder prequential cross-city compression:
// Evaluates BOTH smoothed CFG codelength L_CFG(i -> j) and smoothed CSG contextual
// codelength L_CSG(i -> j) across the EXACT SAME backoff ladder:
//   exact(X, c) -> backoff_cfg(X) -> class_backoff -> rank_backoff -> patch.
// As alpha_ctx -> infinity, L_CSG(i -> j) -> L_CFG(i -> j) identically!
inline PrequentialComparison prequential_csg_vs_cfg(const ContextCsgModel& source_model,
                                                    const ContextDpoResult& target_city,
                                                    double laplace_alpha = 0.5,
                                                    double alpha_ctx_override = -1.0,
                                                    bool use_fine_context = false) {
  PrequentialComparison out{};
  const std::size_t n_target = target_city.hrg.grammar.source_node_count;
  if (n_target == 0 || target_city.dag.steps.empty()) return out;

  const double alpha =
      (std::isfinite(laplace_alpha) && laplace_alpha > 1e-9) ? laplace_alpha : 0.5;
  const double a_ctx =
      (std::isfinite(alpha_ctx_override) && alpha_ctx_override > 1e-9)
          ? alpha_ctx_override
          : ((std::isfinite(source_model.alpha_ctx) && source_model.alpha_ctx > 1e-9)
                 ? source_model.alpha_ctx
                 : 2.0);

  const TypedHRG& src_gr = source_model.grammar;
  const auto& src_nt_ctx_tot =
      use_fine_context ? source_model.nt_ctx_fine_total : source_model.nt_ctx_coarse_total;
  const auto& src_nt_ctx_rule = use_fine_context ? source_model.nt_ctx_fine_rule_counts
                                                 : source_model.nt_ctx_coarse_rule_counts;
  const auto& src_ctx_tot =
      use_fine_context ? source_model.ctx_fine_total : source_model.ctx_coarse_total;
  const auto& src_ctx_cls =
      use_fine_context ? source_model.ctx_fine_class_counts : source_model.ctx_coarse_class_counts;
  const auto& src_ctx_rk =
      use_fine_context ? source_model.ctx_fine_rank_counts : source_model.ctx_coarse_rank_counts;

  // Index source nonterminals, rules, motif classes, and ranks.
  std::map<std::vector<NodeType>, std::uint32_t> src_nt_by_ports;
  for (const auto& nt : src_gr.nonterminals) {
    src_nt_by_ports.emplace(nt.port_node_types, nt.id);
  }
  std::vector<std::size_t> src_nt_totals(src_gr.nonterminals.size(), 0);
  std::map<std::pair<std::uint32_t, std::string>, std::uint32_t> src_rule_id_by_key;
  std::map<ContextCsgModel::ClassKey, std::size_t> src_class_counts;
  std::map<std::size_t, std::size_t> src_rank_counts;
  std::size_t src_total_uses = 0;

  for (const auto& r : src_gr.rules) {
    if (r.lhs_nonterminal < src_nt_totals.size()) {
      src_nt_totals[r.lhs_nonterminal] += r.count;
    }
    src_rule_id_by_key[{r.lhs_nonterminal, r.canonical_key}] = r.id;
    const ContextCsgModel::ClassKey ckey{
        r.boundary_rank, r.is_dendritic_cut_rule,
        r.has_positive_ricci_bridge, r.child_hyperedges.size()};
    src_class_counts[ckey] += r.count;
    src_rank_counts[r.boundary_rank] += r.count;
    src_total_uses += r.count;
  }
  const std::size_t n_classes = std::max<std::size_t>(1, src_class_counts.size());
  const std::size_t n_ranks = std::max<std::size_t>(1, src_rank_counts.size());

  auto class_probs = [&](const ContextCsgModel::ClassKey& ckey,
                         std::uint32_t c_code) -> std::pair<double, double> {
    const auto cit = src_class_counts.find(ckey);
    if (cit == src_class_counts.end() || src_total_uses == 0) return {0.0, 0.0};
    const double p_cfg_cls =
        (static_cast<double>(cit->second) + alpha) /
        (static_cast<double>(src_total_uses) + alpha * static_cast<double>(n_classes + 1));
    std::size_t n_c = 0;
    std::size_t n_c_cls = 0;
    const auto ctot_it = src_ctx_tot.find(c_code);
    if (ctot_it != src_ctx_tot.end()) n_c = ctot_it->second;
    const auto ccls_it = src_ctx_cls.find({c_code, ckey});
    if (ccls_it != src_ctx_cls.end()) n_c_cls = ccls_it->second;
    const double p_csg_cls =
        (static_cast<double>(n_c_cls) + a_ctx * p_cfg_cls) /
        (static_cast<double>(n_c) + a_ctx);
    return {p_cfg_cls, p_csg_cls};
  };

  auto rank_probs = [&](std::size_t rk, std::uint32_t c_code) -> std::pair<double, double> {
    const auto rkit = src_rank_counts.find(rk);
    if (rkit == src_rank_counts.end() || src_total_uses == 0) return {0.0, 0.0};
    const double p_cfg_rk =
        (static_cast<double>(rkit->second) + alpha) /
        (static_cast<double>(src_total_uses) + alpha * static_cast<double>(n_ranks + 1));
    std::size_t n_c = 0;
    std::size_t n_c_rk = 0;
    const auto ctot_it = src_ctx_tot.find(c_code);
    if (ctot_it != src_ctx_tot.end()) n_c = ctot_it->second;
    const auto crk_it = src_ctx_rk.find({c_code, rk});
    if (crk_it != src_ctx_rk.end()) n_c_rk = crk_it->second;
    const double p_csg_rk =
        (static_cast<double>(n_c_rk) + a_ctx * p_cfg_rk) /
        (static_cast<double>(n_c) + a_ctx);
    return {p_cfg_rk, p_csg_rk};
  };

  double cfg_total_bits = 0.0;
  double csg_total_bits = 0.0;
  out.target_steps = target_city.dag.steps.size();

  for (const auto& step : target_city.dag.steps) {
    const HRGRule& tr = target_city.hrg.grammar.rules[step.rule_id];
    const Nonterminal& tnt = target_city.hrg.grammar.nonterminals[step.nonterminal_id];
    const std::uint32_t c_code =
        use_fine_context ? step.context.ctx_fine() : step.context.ctx_coarse();
    const ContextCsgModel::ClassKey ckey{
        tr.boundary_rank, tr.is_dendritic_cut_rule,
        tr.has_positive_ricci_bridge, tr.child_hyperedges.size()};

    const auto ntit = src_nt_by_ports.find(tnt.port_node_types);
    if (ntit != src_nt_by_ports.end()) {
      const std::uint32_t snt = ntit->second;
      const std::size_t n_uses = src_nt_totals[snt];
      const std::size_t k_rules = src_gr.rules_by_nt[snt].size();
      const double denom_cfg =
          static_cast<double>(n_uses) + alpha * static_cast<double>(k_rules + 1);
      const double p_esc = alpha / denom_cfg;
      const double mass_seen = std::max(1e-15, 1.0 - p_esc);
      const double denom_seen =
          static_cast<double>(n_uses) + alpha * static_cast<double>(k_rules);

      std::size_t n_xc = 0;
      const auto xcit = src_nt_ctx_tot.find({snt, c_code});
      if (xcit != src_nt_ctx_tot.end()) n_xc = xcit->second;

      const auto rit = src_rule_id_by_key.find({snt, tr.canonical_key});
      if (rit != src_rule_id_by_key.end()) {
        ++out.exact_nt_rule_hits;
        const std::uint32_t srid = rit->second;
        const double p_cfg_cond =
            (static_cast<double>(src_gr.rules[srid].count) + alpha) / denom_seen;
        const double p_cfg = mass_seen * p_cfg_cond;

        std::size_t n_xcr = 0;
        const auto xcrit = src_nt_ctx_rule.find({snt, c_code, srid});
        if (xcrit != src_nt_ctx_rule.end()) {
          n_xcr = xcrit->second;
          if (n_xcr > 0) ++out.exact_ctx_hits;
        }
        const double p_csg_cond =
            (static_cast<double>(n_xcr) + a_ctx * p_cfg_cond) /
            (static_cast<double>(n_xc) + a_ctx);
        const double p_csg = mass_seen * p_csg_cond;

        cfg_total_bits += -typed_hrg::detail::safe_log2(std::max(p_cfg, 1e-15));
        csg_total_bits += -typed_hrg::detail::safe_log2(std::max(p_csg, 1e-15));
      } else {
        // Seen nonterminal, unseen rule -> matched two-stage escape + contextual class backoff.
        const auto [p_cls_cfg, p_cls_csg] = class_probs(ckey, c_code);
        if (p_cls_cfg > 0.0) {
          ++out.class_backoff_hits;
          cfg_total_bits +=
              -typed_hrg::detail::safe_log2(std::max(p_esc * p_cls_cfg, 1e-15)) +
              0.35 * tr.rule_mdl_bits;
          csg_total_bits +=
              -typed_hrg::detail::safe_log2(std::max(p_esc * p_cls_csg, 1e-15)) +
              0.35 * tr.rule_mdl_bits;
        } else {
          ++out.unseen_hits;
          const double esc_bits =
              -typed_hrg::detail::safe_log2(std::max(p_esc, 1e-15)) + tr.rule_mdl_bits;
          cfg_total_bits += esc_bits;
          csg_total_bits += esc_bits;
        }
      }
    } else {
      // Unseen nonterminal -> matched class backoff -> rank backoff -> patch penalty.
      const auto [p_cls_cfg, p_cls_csg] = class_probs(ckey, c_code);
      if (p_cls_cfg > 0.0) {
        ++out.class_backoff_hits;
        cfg_total_bits +=
            -typed_hrg::detail::safe_log2(std::max(p_cls_cfg, 1e-15)) + 0.5 * tr.rule_mdl_bits;
        csg_total_bits +=
            -typed_hrg::detail::safe_log2(std::max(p_cls_csg, 1e-15)) + 0.5 * tr.rule_mdl_bits;
      } else {
        const auto [p_rk_cfg, p_rk_csg] = rank_probs(tr.boundary_rank, c_code);
        if (p_rk_cfg > 0.0) {
          ++out.rank_backoff_hits;
          cfg_total_bits +=
              -typed_hrg::detail::safe_log2(std::max(p_rk_cfg, 1e-15)) + 0.75 * tr.rule_mdl_bits;
          csg_total_bits +=
              -typed_hrg::detail::safe_log2(std::max(p_rk_csg, 1e-15)) + 0.75 * tr.rule_mdl_bits;
        } else {
          ++out.unseen_hits;
          const double patch_bits =
              typed_hrg::detail::safe_log2(static_cast<double>(src_gr.rules.size() + 2)) +
              tr.rule_mdl_bits;
          cfg_total_bits += patch_bits;
          csg_total_bits += patch_bits;
        }
      }
    }
  }

  const double inv_n = 1.0 / static_cast<double>(n_target);
  out.cfg_bits_per_node = typed_hrg::detail::sanitize_finite(cfg_total_bits * inv_n, 0.0);
  out.csg_bits_per_node = typed_hrg::detail::sanitize_finite(csg_total_bits * inv_n, 0.0);
  out.delta_bits_per_node = out.cfg_bits_per_node - out.csg_bits_per_node;
  out.relative_bit_reduction =
      out.cfg_bits_per_node > 1e-12 ? (out.delta_bits_per_node / out.cfg_bits_per_node) : 0.0;
  return out;
}

// ============================================================================
// 5. 18-Feature CSG Relational-Context Feature Vector (Beyond Paper 5A CFG)
// ============================================================================

struct CsgDerivationFeatures {
  // Contextual Information Theory (4 primary + 2 fine auxiliary)
  double cond_mi_context_raw = 0.0;
  double cond_mi_context_mm = 0.0;
  double context_uncertainty_reduction = 0.0;
  double in_sample_csg_bit_gain = 0.0;

  // Fine-context auxiliary mutual information fields
  double cond_mi_context_fine_raw = 0.0;
  double cond_mi_context_fine_mm = 0.0;

  // Causal Derivation-DAG Re-entrancy, Critical Pairs & Confluence (5)
  double dag_reentrancy_ratio = 0.0;
  double dag_ctx_edge_density = 0.0;
  double parallel_independence_rate = 1.0;
  double critical_pair_density = 0.0;
  double dag_confluence_index = 1.0;

  // Causal Derivation-DAG Geometry & Parallelism (5)
  double dag_box_fractal_dim = 0.0;
  double dag_fractal_r2 = 0.0;
  double fractal_dim_shift_dag_minus_tree = 0.0;
  double dag_antichain_parallelism = 0.0;
  double dag_causal_depth_ratio = 1.0;

  // Empirical Urban-Resilience NAC Violation Rates (4)
  double empirical_nac_cut_violation_rate = 0.0;
  double empirical_nac_enclave_violation_rate = 0.0;
  double empirical_nac_lifeline_violation_rate = 0.0;
  double empirical_nac_total_violation_rate = 0.0;

  std::array<std::pair<const char*, double>, 18> named_features() const noexcept {
    return {{
        {"cond_mi_context_raw", cond_mi_context_raw},
        {"cond_mi_context_mm", cond_mi_context_mm},
        {"context_uncertainty_reduction", context_uncertainty_reduction},
        {"in_sample_csg_bit_gain", in_sample_csg_bit_gain},
        {"dag_reentrancy_ratio", dag_reentrancy_ratio},
        {"dag_ctx_edge_density", dag_ctx_edge_density},
        {"parallel_independence_rate", parallel_independence_rate},
        {"critical_pair_density", critical_pair_density},
        {"dag_confluence_index", dag_confluence_index},
        {"dag_box_fractal_dim", dag_box_fractal_dim},
        {"dag_fractal_r2", dag_fractal_r2},
        {"fractal_dim_shift_dag_minus_tree", fractal_dim_shift_dag_minus_tree},
        {"dag_antichain_parallelism", dag_antichain_parallelism},
        {"dag_causal_depth_ratio", dag_causal_depth_ratio},
        {"empirical_nac_cut_violation_rate", empirical_nac_cut_violation_rate},
        {"empirical_nac_enclave_violation_rate", empirical_nac_enclave_violation_rate},
        {"empirical_nac_lifeline_violation_rate", empirical_nac_lifeline_violation_rate},
        {"empirical_nac_total_violation_rate", empirical_nac_total_violation_rate}
    }};
  }

  bool all_finite() const noexcept {
    for (const auto& [name, val] : named_features()) {
      (void)name;
      if (!std::isfinite(val)) return false;
    }
    return std::isfinite(cond_mi_context_fine_raw) && std::isfinite(cond_mi_context_fine_mm);
  }
};

inline CsgDerivationFeatures extract_csg_features(const ContextDpoResult& induced) {
  CsgDerivationFeatures fv{};
  const ContextInfoStats& info = induced.model.info_stats;
  const CriticalPairReport& cp = induced.critical_pairs;

  fv.cond_mi_context_raw = info.cond_mi_coarse_raw;
  fv.cond_mi_context_mm = info.cond_mi_coarse_mm;
  fv.cond_mi_context_fine_raw = info.cond_mi_fine_raw;
  fv.cond_mi_context_fine_mm = info.cond_mi_fine_mm;
  fv.context_uncertainty_reduction = info.context_uncertainty_reduction;
  fv.in_sample_csg_bit_gain = info.in_sample_csg_bit_gain;

  fv.dag_reentrancy_ratio = cp.dag_reentrancy_ratio;
  fv.dag_ctx_edge_density = cp.dag_ctx_edge_density;
  fv.parallel_independence_rate = cp.parallel_independence_rate;
  fv.critical_pair_density = cp.critical_pair_density;
  fv.dag_confluence_index = cp.dag_confluence_index;

  fv.dag_box_fractal_dim = cp.dag_box_fractal_dim;
  fv.dag_fractal_r2 = cp.dag_fractal_r2;
  fv.fractal_dim_shift_dag_minus_tree = cp.fractal_dim_shift_dag_minus_tree;
  fv.dag_antichain_parallelism = cp.dag_antichain_parallelism;
  fv.dag_causal_depth_ratio = cp.dag_causal_depth_ratio;

  const std::size_t t = induced.dag.steps.size();
  if (t > 0) {
    std::size_t n_cut = 0;
    std::size_t n_enc = 0;
    std::size_t n_lif = 0;
    std::size_t n_any = 0;
    for (const auto& st : induced.dag.steps) {
      if (st.nac_eval.cut_bottleneck_violated) ++n_cut;
      if (st.nac_eval.mono_enclave_violated) ++n_enc;
      if (st.nac_eval.lifeline_isolation_violated) ++n_lif;
      if (!st.nac_eval.passed) ++n_any;
    }
    const double inv_t = 1.0 / static_cast<double>(t);
    fv.empirical_nac_cut_violation_rate = static_cast<double>(n_cut) * inv_t;
    fv.empirical_nac_enclave_violation_rate = static_cast<double>(n_enc) * inv_t;
    fv.empirical_nac_lifeline_violation_rate = static_cast<double>(n_lif) * inv_t;
    fv.empirical_nac_total_violation_rate = static_cast<double>(n_any) * inv_t;
  }

  return fv;
}

inline CsgDerivationFeatures extract_csg_features(const TypedGraph& g,
                                                  ContextDpoOptions opt = {}) {
  const ContextDpoResult induced = induce_context_dpo(g, opt);
  return extract_csg_features(induced);
}

// ============================================================================
// 6. Context-Sensitive Constructive Procedural City Generator & 4-Way Ablation
// ============================================================================

inline double l1_total_variation_distance(
    const TypedGraph& g,
    const std::array<double, TypeLattice::kLevel1Count>& ref_dist) noexcept {
  if (g.node_count() == 0) return 1.0;
  const auto h = g.l1_histogram();
  const double inv_n = 1.0 / static_cast<double>(g.node_count());
  double l1_sum = 0.0;
  for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
    const double p = static_cast<double>(h[f]) * inv_n;
    l1_sum += std::fabs(p - ref_dist[f]);
  }
  return std::clamp(0.5 * l1_sum, 0.0, 1.0);
}

// Fraction of BuiltShelterAndActivity nodes that suffer from spatial/functional
// isolation: either (a) no path of length <= lifeline_max_hops to any Lifeline,
// Civic, or Mobility backbone node, (b) degree <= 1 dead-end cut-leaf, or
// (c) trapped in a purely mono-functional shelter-only 1-hop neighborhood.
inline double enclave_isolation_rate(const TypedGraph& g,
                                     std::size_t lifeline_max_hops = 3) {
  const std::size_t n = g.node_count();
  if (n == 0) return 0.0;

  std::vector<std::size_t> dist(n, kNoNode);
  std::queue<std::size_t> q;
  for (std::size_t i = 0; i < n; ++i) {
    if (is_backbone_type(g.nodes[i].type)) {
      dist[i] = 0u;
      q.push(i);
    }
  }
  while (!q.empty()) {
    const std::size_t u = q.front();
    q.pop();
    if (dist[u] >= lifeline_max_hops) continue;
    for (const auto& [v, eidx] : g.adj[u]) {
      (void)eidx;
      if (dist[v] == kNoNode) {
        dist[v] = dist[u] + 1u;
        q.push(v);
      }
    }
  }

  std::size_t n_shelter = 0;
  std::size_t n_isolated = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (!TypeLattice::is_shelter(g.nodes[i].type)) continue;
    ++n_shelter;
    const std::size_t deg = g.adj[i].size();
    bool mono_nb = (deg > 0);
    for (const auto& [v, eidx] : g.adj[i]) {
      (void)eidx;
      if (!TypeLattice::is_shelter(g.nodes[v].type)) {
        mono_nb = false;
        break;
      }
    }
    const bool lifeline_far = (dist[i] > lifeline_max_hops);
    const bool cut_leaf = (deg <= 1u);
    if (lifeline_far || cut_leaf || mono_nb) {
      ++n_isolated;
    }
  }
  return n_shelter > 0 ? static_cast<double>(n_isolated) / static_cast<double>(n_shelter) : 0.0;
}

struct ContextProceduralOptions {
  std::uint64_t seed = 42;
  std::size_t target_nodes = 64;
  std::size_t max_depth = 16;

  // Baseline global constructive tilting terms.
  double bridge_boost = 1.5;
  double dendritic_penalty = 1.5;
  double lifeline_boost = 1.25;

  // Context-adaptive constructive resilience tilting terms.
  bool enable_context_adaptive_tilting = true;
  double ctx_lifeline_adapt = 2.25;
  double ctx_cut_adapt = 2.50;
  double ctx_diversity_adapt = 2.00;
  double l1_fidelity_weight = 1.25;

  // Live NAC enforcement and context granularity.
  bool enforce_nacs = true;
  NacSpec nac_spec{};
  bool use_fine_context = false;

  // Neutrality Declaration Section 3.6 Purpose Mode.
  PurposeMode purpose = PurposeMode::PreventiveUrbanDesign;
};

struct ContextProceduralResult {
  FirewallVerdict firewall{};
  TypedGraph graph{};
  std::size_t rewrites = 0;
  std::size_t gluing_verified_steps = 0;

  std::size_t nac_refusal_count = 0;
  std::size_t nac_cut_refusals = 0;
  std::size_t nac_enclave_refusals = 0;
  std::size_t nac_lifeline_refusals = 0;
  std::size_t nac_preventable_steps = 0;
  std::size_t nac_applied_violations = 0;
  double nac_refusal_rate = 0.0;
  double nac_enforcement_rate = 1.0;
  double nac_compliance_rate = 1.0;

  std::size_t bridge_rules_applied = 0;
  std::size_t dendritic_rules_applied = 0;
  std::size_t lifeline_rules_applied = 0;
  std::size_t mixed_rules_applied = 0;
  bool truncated = false;
};

// Context-Sensitive Constructive Procedural City Generator with Live NAC Guards
// and Exact Ehrig DPO Gluing Verification (Section 3.6 Firewall Gated).
inline ContextProceduralResult sample_context_dpo_city(
    const ContextCsgModel& model,
    const ContextProceduralOptions& opt = {}) {
  ContextProceduralResult out{};
  out.firewall = evaluate_urban_grammar_firewall(opt.purpose);
  if (!out.firewall.admitted) return out;

  const TypedHRG& gr = model.grammar;
  if (gr.nonterminals.empty() || gr.rules.empty()) return out;

  // Ensure matching DpoRule array exists even if caller populated model manually.
  std::vector<DpoRule> local_dpo_rules;
  const std::vector<DpoRule>* dpo_ptr = &model.dpo_rules;
  if (model.dpo_rules.size() != gr.rules.size()) {
    local_dpo_rules.reserve(gr.rules.size());
    for (std::uint32_t rid = 0; rid < gr.rules.size(); ++rid) {
      local_dpo_rules.push_back(make_dpo_rule_from_hrg(gr, rid, opt.nac_spec));
    }
    dpo_ptr = &local_dpo_rules;
  }
  const std::vector<DpoRule>& dpo_rules = *dpo_ptr;

  // Precompute rule-level urban motif summaries for fast context-adaptive scoring.
  struct RuleSummary {
    bool has_lifeline_or_civic = false;
    bool is_mixed_family = false;
    bool is_cycle_closing = false;
    std::array<std::size_t, TypeLattice::kLevel1Count> l1_counts{};
    std::uint8_t l1_mask = 0u;
  };
  std::vector<RuleSummary> rsum(gr.rules.size());
  std::size_t total_rule_uses = 0;
  for (std::size_t rid = 0; rid < gr.rules.size(); ++rid) {
    const HRGRule& r = gr.rules[rid];
    total_rule_uses += r.count;
    RuleSummary& rs = rsum[rid];
    for (const auto& in : r.internal_nodes) {
      if (in.type.l1 < TypeLattice::kLevel1Count) {
        rs.l1_counts[in.type.l1]++;
        rs.l1_mask = static_cast<std::uint8_t>(rs.l1_mask | (1u << in.type.l1));
      }
      if (TypeLattice::is_lifeline_or_civic(in.type)) rs.has_lifeline_or_civic = true;
    }
    std::size_t n_fam = 0;
    for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
      if ((rs.l1_mask & (1u << f)) != 0u) ++n_fam;
    }
    rs.is_mixed_family = r.has_cross_type_triad || (n_fam >= 2u);
    rs.is_cycle_closing =
        r.has_positive_ricci_bridge ||
        (!r.is_dendritic_cut_rule && r.boundary_rank >= 2u &&
         r.terminal_edges.size() >= r.internal_nodes.size() + 1u);
  }
  const double inv_total_uses =
      total_rule_uses > 0 ? 1.0 / static_cast<double>(total_rule_uses)
                          : 1.0 / static_cast<double>(gr.rules.size());

  // Normalize reference L1 distribution for fidelity feedback.
  std::array<double, TypeLattice::kLevel1Count> ref_l1 = model.empirical_l1_dist;
  double ref_sum = 0.0;
  for (double p : ref_l1) ref_sum += std::max(0.0, p);
  if (ref_sum <= 1e-12) {
    std::array<double, TypeLattice::kLevel1Count> acc{};
    double tot = 0.0;
    for (std::size_t rid = 0; rid < gr.rules.size(); ++rid) {
      const double w = static_cast<double>(std::max<std::size_t>(1, gr.rules[rid].count));
      for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
        acc[f] += w * static_cast<double>(rsum[rid].l1_counts[f]);
        tot += w * static_cast<double>(rsum[rid].l1_counts[f]);
      }
    }
    if (tot > 0.0) {
      for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) ref_l1[f] = acc[f] / tot;
    }
  } else {
    for (double& p : ref_l1) p = std::max(0.0, p) / ref_sum;
  }

  const std::size_t target_nodes = std::max<std::size_t>(4, opt.target_nodes);
  const std::size_t hard_cap = std::max<std::size_t>(target_nodes * 2, target_nodes + 32);

  struct PendingHyperedge {
    std::uint32_t nt_id = 0;
    std::vector<std::size_t> ext_nodes;
    std::size_t depth = 0;
    std::uint8_t parent_nt_class = 0u;
  };

  std::vector<PendingHyperedge> queue;
  queue.push_back(PendingHyperedge{gr.axiom_nonterminal, {}, 0, 0u});
  std::size_t head = 0;

  calx::random::Stream rng(opt.seed, 0xC56D9001u,
                           static_cast<std::uint32_t>(target_nodes),
                           opt.enforce_nacs ? 1u : 0u);

  // Determine smallest non-dendritic multi-port recursive rule rank (clamped to [4, 8])
  // so ambient port recruitment reaches woven recursive rules without over-recruiting.
  std::size_t recruit_cap = 5u;
  std::size_t min_woven_rec_rank = kNoNode;
  for (const auto& r : gr.rules) {
    if (!r.child_hyperedges.empty() && r.boundary_rank >= 2u &&
        (r.has_positive_ricci_bridge || r.has_lifeline_redundancy || !r.is_dendritic_cut_rule)) {
      min_woven_rec_rank = std::min(min_woven_rec_rank, r.boundary_rank);
    }
  }
  if (min_woven_rec_rank != kNoNode) {
    recruit_cap = std::clamp<std::size_t>(min_woven_rec_rank, 4u, 8u);
  }

  auto match_ports_for_rule = [&](const HRGRule& rule,
                                  const std::vector<std::size_t>& ext_nodes)
      -> std::vector<std::size_t> {
    const std::size_t k = rule.boundary_rank;
    const std::size_t avail = ext_nodes.size();
    const Nonterminal& rnt = gr.nonterminals[rule.lhs_nonterminal];
    std::vector<std::size_t> matched(k, 0);
    std::vector<std::uint8_t> used(avail, 0u);
    for (std::size_t p = 0; p < k; ++p) {
      std::size_t best_j = kNoNode;
      int best_score = -1;
      std::size_t best_deg = kNoNode;
      for (std::size_t j = 0; j < avail; ++j) {
        if (used[j]) continue;
        const NodeType ht = out.graph.nodes[ext_nodes[j]].type.project_to_level(gr.level);
        int sc = 0;
        if (p < rnt.port_node_types.size() && ht == rnt.port_node_types[p]) sc = 2;
        else if (p < rnt.port_node_types.size() && ht.l1 == rnt.port_node_types[p].l1) sc = 1;
        const std::size_t deg = out.graph.degree(ext_nodes[j]);
        if (sc > best_score || (sc == best_score && deg < best_deg)) {
          best_score = sc;
          best_deg = deg;
          best_j = j;
        }
      }
      if (best_j == kNoNode) best_j = 0;
      used[best_j] = 1u;
      matched[p] = ext_nodes[best_j];
    }
    return matched;
  };

  while (head < queue.size()) {
    const PendingHyperedge cur = queue[head++];
    if (out.graph.node_count() >= hard_cap) {
      out.truncated = true;
      break;
    }

    const std::size_t pending_est = (queue.size() - head) * 3u;
    const bool must_terminate =
        (out.graph.node_count() + pending_est >= target_nodes) ||
        (cur.depth >= opt.max_depth);
    const bool want_grow =
        !must_terminate &&
        (out.graph.node_count() + pending_est < target_nodes);

    // 1. Inspect LIVE partial city graph G_t to compute real-time ambient context phi(C).
    const AmbientNeighborhood amb =
        extract_ambient_neighborhood(out.graph, cur.ext_nodes, cur.parent_nt_class);
    const AmbientContextSignature& ctx = amb.signature;
    const std::uint32_t c_code = opt.use_fine_context ? ctx.ctx_fine() : ctx.ctx_coarse();

    // Context-sensitive DPO degree-balanced, triangle-closing ambient patch recruitment:
    // Unlike context-free HRG (restricted strictly to inherited ports cur.ext_nodes),
    // a context-sensitive DPO rewrite can recruit a compact, mutually adjacent local
    // patch from N_{1,2}(K; G_t) \ K. Greedily adding low-degree vertices with maximum
    // internal adjacency to the growing interface patch preserves triangle closure
    // (positive augmented Forman-Ricci curvature) while avoiding vulnerable hubs.
    std::vector<std::size_t> effective_ext = cur.ext_nodes;
    if (opt.enable_context_adaptive_tilting && !effective_ext.empty() &&
        (effective_ext.size() == 1u || ctx.ambient_degree_regime == 0u) &&
        effective_ext.size() < recruit_cap && amb.nodes_2hop.size() > effective_ext.size()) {
      std::set<std::size_t> in_ext(effective_ext.begin(), effective_ext.end());
      while (effective_ext.size() < recruit_cap) {
        std::size_t best_u = kNoNode;
        int best_prio = std::numeric_limits<int>::min();
        for (std::size_t u : amb.nodes_2hop) {
          if (in_ext.count(u) || u >= out.graph.node_count()) continue;
          int adj_to_patch = 0;
          for (const auto& [nb, eidx] : out.graph.adj[u]) {
            (void)eidx;
            if (in_ext.count(nb)) ++adj_to_patch;
          }
          if (adj_to_patch == 0) continue;
          const int deg = static_cast<int>(out.graph.degree(u));
          int prio = 50 * adj_to_patch - 10 * deg;
          if (deg <= 5 && TypeLattice::is_lifeline_or_civic(out.graph.nodes[u].type)) prio += 20;
          if (prio > best_prio || (prio == best_prio && u < best_u)) {
            best_prio = prio;
            best_u = u;
          }
        }
        if (best_u == kNoNode) break;
        effective_ext.push_back(best_u);
        in_ext.insert(best_u);
      }
    }
    const std::size_t avail_ports = effective_ext.size();

    // Determine ambient L1 family mask for diversity-complementing rule boost.
    std::uint8_t amb_fam_mask = 0u;
    for (std::size_t u : amb.nodes_2hop) {
      const std::uint8_t f = out.graph.nodes[u].type.l1;
      if (f < TypeLattice::kLevel1Count) {
        amb_fam_mask = static_cast<std::uint8_t>(amb_fam_mask | (1u << f));
      }
    }

    // 2. Gather candidate productions with contextual probabilities P_CSG(r | X, phi(C)).
    std::vector<std::pair<std::uint32_t, double>> cands;
    std::set<std::uint32_t> seen_ids;
    if (cur.nt_id < gr.rules_by_nt.size()) {
      for (std::uint32_t rid : gr.rules_by_nt[cur.nt_id]) {
        const HRGRule& r = gr.rules[rid];
        if (r.boundary_rank > avail_ports) continue;
        const double p_csg = std::max(
            1e-6, model.context_rule_prob(cur.nt_id, rid, c_code, opt.use_fine_context));
        cands.push_back({rid, p_csg});
        seen_ids.insert(rid);
      }
    }

    // Termination / growth pool handling (mirrors TP-HRG semantics).
    if (must_terminate) {
      std::vector<std::pair<std::uint32_t, double>> leaves;
      for (const auto& [rid, prob] : cands) {
        if (gr.rules[rid].child_hyperedges.empty()) leaves.push_back({rid, prob});
      }
      if (leaves.empty()) {
        for (const auto& r : gr.rules) {
          if (r.child_hyperedges.empty() && r.boundary_rank <= avail_ports &&
              (avail_ports == 0 || r.boundary_rank >= 1)) {
            leaves.push_back(
                {r.id, std::max(1e-6, static_cast<double>(r.count) * inv_total_uses)});
          }
        }
      }
      if (!leaves.empty()) {
        cands = std::move(leaves);
        seen_ids.clear();
        for (const auto& [rid, p] : cands) {
          (void)p;
          seen_ids.insert(rid);
        }
      }
    } else if (want_grow) {
      bool any_nonleaf = false;
      for (const auto& [rid, prob] : cands) {
        (void)prob;
        if (!gr.rules[rid].child_hyperedges.empty()) {
          any_nonleaf = true;
          break;
        }
      }
      if (!any_nonleaf) {
        for (const auto& r : gr.rules) {
          if (!seen_ids.count(r.id) && !r.child_hyperedges.empty() &&
              r.boundary_rank <= avail_ports && (avail_ports == 0 || r.boundary_rank >= 1)) {
            cands.push_back(
                {r.id, 0.5 * std::max(1e-6, static_cast<double>(r.count) * inv_total_uses)});
            seen_ids.insert(r.id);
          }
        }
      }
    }

    // Smooth rank-compatible backoff pool whenever adaptive tilting or live NAC
    // enforcement is active so NAC-compliant / context-adaptive alternatives are reachable.
    if ((opt.enable_context_adaptive_tilting || opt.enforce_nacs) && avail_ports >= 1) {
      for (const auto& r : gr.rules) {
        if (seen_ids.count(r.id)) continue;
        if (r.boundary_rank >= 1 && r.boundary_rank <= avail_ports) {
          if (must_terminate && !r.child_hyperedges.empty()) continue;
          const double gprob = std::max(1e-6, static_cast<double>(r.count) * inv_total_uses);
          cands.push_back({r.id, 0.35 * gprob});
          seen_ids.insert(r.id);
        }
      }
    }

    if (cands.empty()) continue;

    // 3. Evaluate all 3 live NAC predicates on every candidate expansion.
    struct ScoredCandidate {
      std::uint32_t rule_id = 0;
      double base_prob = 0.0;
      std::vector<std::size_t> matched_ext;
      NacEvaluation nac_eval{};
    };
    std::vector<ScoredCandidate> pool;
    pool.reserve(cands.size());

    std::size_t n_nac_pass = 0;
    std::size_t n_nac_fail = 0;
    std::uint8_t step_violated_union = 0u;

    for (const auto& [rid, prob] : cands) {
      ScoredCandidate sc{};
      sc.rule_id = rid;
      sc.base_prob = prob;
      const auto& port_pool =
          (gr.rules[rid].boundary_rank <= cur.ext_nodes.size()) ? cur.ext_nodes : effective_ext;
      sc.matched_ext = match_ports_for_rule(gr.rules[rid], port_pool);
      if (opt.enforce_nacs) {
        sc.nac_eval = evaluate_structural_nacs(
            out.graph, dpo_rules[rid], sc.matched_ext, ctx, opt.nac_spec,
            true, true, true);
        if (sc.nac_eval.passed) {
          ++n_nac_pass;
        } else {
          ++n_nac_fail;
          step_violated_union =
              static_cast<std::uint8_t>(step_violated_union | sc.nac_eval.violated_mask);
        }
      }
      pool.push_back(std::move(sc));
    }

    // Reject NAC-violating candidates whenever at least one NAC-compliant alternative exists.
    std::vector<std::size_t> active_indices;
    active_indices.reserve(pool.size());
    if (opt.enforce_nacs && n_nac_fail > 0 && n_nac_pass > 0) {
      ++out.nac_preventable_steps;
      ++out.nac_refusal_count;
      if ((step_violated_union & kNacCutBottleneck) != 0u) ++out.nac_cut_refusals;
      if ((step_violated_union & kNacMonoFunctionalEnclave) != 0u) ++out.nac_enclave_refusals;
      if ((step_violated_union & kNacLifelineIsolation) != 0u) ++out.nac_lifeline_refusals;
      for (std::size_t i = 0; i < pool.size(); ++i) {
        if (pool[i].nac_eval.passed) active_indices.push_back(i);
      }
    } else {
      for (std::size_t i = 0; i < pool.size(); ++i) active_indices.push_back(i);
    }

    // Prevent premature queue extinction while still well below target_nodes.
    if (want_grow && head == queue.size() && out.graph.node_count() * 2 < target_nodes) {
      std::vector<std::size_t> non_leaves;
      for (std::size_t idx : active_indices) {
        if (!gr.rules[pool[idx].rule_id].child_hyperedges.empty()) non_leaves.push_back(idx);
      }
      if (!non_leaves.empty()) active_indices = std::move(non_leaves);
    }

    // 4. Context-adaptive constructive resilience tilting + L1 fidelity regularization.
    const auto cur_h1 = out.graph.l1_histogram();
    const double cur_n = static_cast<double>(std::max<std::size_t>(1, out.graph.node_count()));

    const double b_bridge = typed_hrg::detail::sanitize_finite(opt.bridge_boost, 0.0);
    const double b_dend = typed_hrg::detail::sanitize_finite(opt.dendritic_penalty, 0.0);
    const double b_life = typed_hrg::detail::sanitize_finite(opt.lifeline_boost, 0.0);
    const double a_life = typed_hrg::detail::sanitize_finite(opt.ctx_lifeline_adapt, 0.0);
    const double a_cut = typed_hrg::detail::sanitize_finite(opt.ctx_cut_adapt, 0.0);
    const double a_div = typed_hrg::detail::sanitize_finite(opt.ctx_diversity_adapt, 0.0);
    const double w_l1 = typed_hrg::detail::sanitize_finite(opt.l1_fidelity_weight, 0.0);

    std::vector<double> weights;
    weights.reserve(active_indices.size());
    double wsum = 0.0;

    for (std::size_t idx : active_indices) {
      const ScoredCandidate& sc = pool[idx];
      const HRGRule& r = gr.rules[sc.rule_id];
      const RuleSummary& rs = rsum[sc.rule_id];

      double eta = b_bridge * (r.has_positive_ricci_bridge ? 1.0 : 0.0) +
                   b_life * (r.has_lifeline_redundancy ? 1.0 : 0.0) -
                   b_dend * (r.is_dendritic_cut_rule ? 1.0 : 0.0);

      // Gentle preference for non-dendritic multi-port recursive rules while growing.
      if (want_grow && !r.child_hyperedges.empty() && r.boundary_rank >= 2u &&
          (!r.is_dendritic_cut_rule || r.has_positive_ricci_bridge)) {
        eta += 1.25;
      }

      if (opt.enable_context_adaptive_tilting) {
        // Axis A: Ambient lifeline deficit -> boost lifeline/civic attaching rules.
        if (!ctx.ambient_lifeline_present) {
          if (rs.has_lifeline_or_civic || r.has_lifeline_redundancy) eta += a_life;
        }
        // Axis B: Fragile ambient degree regime -> boost multi-port cycle-closing rules,
        // strongly penalize rank-1 dendritic cut rules.
        if (ctx.ambient_degree_regime == 0u) {
          if (rs.is_cycle_closing || r.boundary_rank >= 2u) eta += a_cut;
          if (r.boundary_rank == 1u || r.is_dendritic_cut_rule) eta -= a_cut;
        }
        // Axis C: Mono-functional ambient enclave -> boost cross-family mixing rules.
        if (!ctx.ambient_family_diversity) {
          const bool adds_new_fam = ((rs.l1_mask & static_cast<std::uint8_t>(~amb_fam_mask)) != 0u);
          if (rs.is_mixed_family || adds_new_fam) eta += a_div;
        }
        // Gentle L1 distribution fidelity control so generated cities retain empirical type mix.
        if (w_l1 > 0.0 && out.graph.node_count() >= 4 && !r.internal_nodes.empty()) {
          double fid_score = 0.0;
          for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
            if (rs.l1_counts[f] == 0) continue;
            const double cur_p = static_cast<double>(cur_h1[f]) / cur_n;
            const double deficit = ref_l1[f] - cur_p;
            fid_score += (static_cast<double>(rs.l1_counts[f]) /
                          static_cast<double>(r.internal_nodes.size())) *
                         deficit;
          }
          eta += w_l1 * std::clamp(fid_score * 4.0, -2.5, 2.5);
        }
      }

      const double w = sc.base_prob * std::exp(std::clamp(eta, -10.0, 10.0));
      weights.push_back(w);
      wsum += w;
    }

    std::size_t pick_pos = active_indices.size() - 1u;
    if (wsum > 0.0) {
      double u = rng.uniform() * wsum;
      for (std::size_t i = 0; i < weights.size(); ++i) {
        if (u <= weights[i]) {
          pick_pos = i;
          break;
        }
        u -= weights[i];
      }
    }

    const ScoredCandidate& chosen = pool[active_indices[pick_pos]];
    const HRGRule& rule = gr.rules[chosen.rule_id];
    const DpoRule& dpo_rule = dpo_rules[chosen.rule_id];
    const std::size_t k = rule.boundary_rank;
    const std::size_t m = rule.internal_nodes.size();

    // 5. Verify exact Ehrig DPO gluing conditions before executing pushout.
    const DpoGluingCheck gc = verify_dpo_gluing_condition(
        out.graph, dpo_rule, DpoMatch{chosen.matched_ext}, false, false);
    if (!gc.valid) continue;
    ++out.gluing_verified_steps;

    if (opt.enforce_nacs && !chosen.nac_eval.passed) {
      ++out.nac_applied_violations;
    }

    // 6. Execute pushout gluing along matched boundary interface K.
    double cx = 0.0;
    double cy = 0.0;
    if (k > 0) {
      for (std::size_t gid : chosen.matched_ext) {
        cx += out.graph.nodes[gid].x;
        cy += out.graph.nodes[gid].y;
      }
      cx /= static_cast<double>(k);
      cy /= static_cast<double>(k);
    }
    const double theta = rng.uniform(0.0, 6.283185307179586);
    const double cs = std::cos(theta);
    const double sn = std::sin(theta);

    std::vector<std::size_t> local_to_global(k + m, 0);
    for (std::size_t p = 0; p < k; ++p) local_to_global[p] = chosen.matched_ext[p];
    for (std::size_t j = 0; j < m; ++j) {
      const HRGInternalNode& in = rule.internal_nodes[j];
      const double rx = cs * in.dx - sn * in.dy + rng.normal(0.0, 0.05);
      const double ry = sn * in.dx + cs * in.dy + rng.normal(0.0, 0.05);
      local_to_global[k + j] = out.graph.add_node(cx + rx, cy + ry, in.type, in.attr);
    }

    for (const auto& e : rule.terminal_edges) {
      if (e.u < local_to_global.size() && e.v < local_to_global.size()) {
        out.graph.add_edge(local_to_global[e.u], local_to_global[e.v], e.kind, e.weight);
      }
    }

    const std::uint8_t next_parent_cls = parent_rank_bucket(k);
    for (const auto& ch : rule.child_hyperedges) {
      PendingHyperedge pe{};
      pe.nt_id = ch.nonterminal_id;
      pe.depth = cur.depth + 1u;
      pe.parent_nt_class = next_parent_cls;
      pe.ext_nodes.reserve(ch.attachment_ports.size());
      for (std::size_t ap : ch.attachment_ports) {
        if (ap < local_to_global.size()) pe.ext_nodes.push_back(local_to_global[ap]);
      }
      queue.push_back(std::move(pe));
    }

    ++out.rewrites;
    if (rule.has_positive_ricci_bridge) ++out.bridge_rules_applied;
    if (rule.is_dendritic_cut_rule) ++out.dendritic_rules_applied;
    if (rule.has_lifeline_redundancy) ++out.lifeline_rules_applied;
    if (rsum[chosen.rule_id].is_mixed_family) ++out.mixed_rules_applied;
  }

  if (out.rewrites > 0) {
    out.nac_refusal_rate =
        static_cast<double>(out.nac_refusal_count) / static_cast<double>(out.rewrites);
    out.nac_compliance_rate =
        static_cast<double>(out.rewrites - out.nac_applied_violations) /
        static_cast<double>(out.rewrites);
  }
  const std::size_t total_viol_opp = out.nac_preventable_steps + out.nac_applied_violations;
  out.nac_enforcement_rate =
      total_viol_opp > 0
          ? static_cast<double>(out.nac_preventable_steps) / static_cast<double>(total_viol_opp)
          : 1.0;
  return out;
}

struct FourWayCohortSummary {
  double schneider_r_targeted_mean = 0.0;
  double schneider_r_targeted_std = 0.0;
  double schneider_r_random_mean = 0.0;
  double schneider_r_random_std = 0.0;
  double percolation_pc_mean = 0.0;
  double percolation_pc_std = 0.0;
  double gmcc_survival_mean = 0.0;
  double gmcc_survival_std = 0.0;
  double lifeline_reach_mean = 0.0;
  double lifeline_reach_std = 0.0;
  double mean_ricci_mean = 0.0;
  double mean_ricci_std = 0.0;
  double l1_tv_distance_mean = 0.0;
  double l1_tv_distance_std = 0.0;
  double nac_refusal_rate_mean = 0.0;
  double nac_refusal_rate_std = 0.0;
  double enclave_isolation_rate_mean = 0.0;
  double enclave_isolation_rate_std = 0.0;
  double mean_nodes = 0.0;
  double mean_edges = 0.0;
};

struct FourWayAblationReport {
  FirewallVerdict firewall{};
  FourWayCohortSummary bridge_ablated{};
  FourWayCohortSummary cfg_baseline{};
  FourWayCohortSummary cfg_constructive{};
  FourWayCohortSummary csg_dpo_nac_constructive{};

  // Causal deltas: CSG+DPO+NAC Constructive minus Bridge-Ablated.
  double delta_r_targ_vs_ablated = 0.0;
  double delta_pc_vs_ablated = 0.0;
  double delta_gmcc_vs_ablated = 0.0;
  double delta_lifeline_vs_ablated = 0.0;
  double delta_enclave_vs_ablated = 0.0;

  // Causal deltas: CSG+DPO+NAC Constructive minus CFG Baseline.
  double delta_r_targ_vs_cfg_base = 0.0;
  double delta_pc_vs_cfg_base = 0.0;
  double delta_gmcc_vs_cfg_base = 0.0;
  double delta_lifeline_vs_cfg_base = 0.0;
  double delta_enclave_vs_cfg_base = 0.0;

  // Causal deltas: CSG+DPO+NAC Constructive minus CFG Constructive.
  double delta_r_targ_vs_cfg_const = 0.0;
  double delta_enclave_vs_cfg_const = 0.0;
  double delta_l1_tv_vs_cfg_const = 0.0;
};

// Matched-seed 4-way generative ablation comparing:
// 1. bridge_ablated (dendritic fragile counterfactual),
// 2. cfg_baseline (Paper 5A empirical context-free grammar),
// 3. cfg_constructive (Paper 5A context-free exponential tilting),
// 4. csg_dpo_nac_constructive (Paper 5B ambient context-adaptive DPO + live NAC).
inline FourWayAblationReport run_four_way_cfg_vs_csg_ablation(
    const TypedHRG& cfg_grammar,
    const ContextCsgModel& csg_model,
    std::uint64_t seed = 101,
    std::size_t n_samples = 12,
    std::size_t target_nodes = 0,
    PurposeMode purpose = PurposeMode::PreventiveUrbanDesign) {
  FourWayAblationReport rep{};
  rep.firewall = evaluate_urban_grammar_firewall(purpose);
  if (!rep.firewall.admitted || n_samples == 0 || cfg_grammar.rules.empty() ||
      csg_model.grammar.rules.empty()) {
    return rep;
  }

  const std::size_t tnodes =
      target_nodes > 0 ? target_nodes : std::max<std::size_t>(24, cfg_grammar.source_node_count);
  const auto& ref_l1 = csg_model.empirical_l1_dist;

  auto summarize_samples = [&](const std::vector<TypedGraph>& graphs,
                               const std::vector<double>& nac_ref_rates) -> FourWayCohortSummary {
    const std::size_t ns = graphs.size();
    std::vector<double> r_targ, r_rand, pcs, gmccs, lreach, riccis, tvs, enclaves;
    r_targ.reserve(ns);
    r_rand.reserve(ns);
    pcs.reserve(ns);
    gmccs.reserve(ns);
    lreach.reserve(ns);
    riccis.reserve(ns);
    tvs.reserve(ns);
    enclaves.reserve(ns);
    double sum_n = 0.0;
    double sum_e = 0.0;

    for (std::size_t s = 0; s < ns; ++s) {
      const TypedGraph& cg = graphs[s];
      sum_n += static_cast<double>(cg.node_count());
      sum_e += static_cast<double>(cg.edge_count());

      const std::uint64_t eval_seed = seed + s * 7919ULL + 17ULL;
      r_targ.push_back(schneider_r_targeted(cg));
      r_rand.push_back(schneider_r_random(cg, eval_seed ^ 0x101u, 10));
      pcs.push_back(percolation_thresholds(cg, eval_seed ^ 0x202u, 12).bond_pc);
      const double gm_r = gmcc_survival(cg, 0.20, false, eval_seed ^ 0x303u, 10);
      const double gm_t = gmcc_survival(cg, 0.20, true, eval_seed ^ 0x404u, 1);
      gmccs.push_back(0.5 * (gm_r + gm_t));
      lreach.push_back(lifeline_reachability_under_shock(cg, 0.15, eval_seed ^ 0x505u, 10));
      riccis.push_back(mean_forman_ricci(cg));
      tvs.push_back(l1_total_variation_distance(cg, ref_l1));
      enclaves.push_back(enclave_isolation_rate(cg, 3));
    }

    FourWayCohortSummary cs{};
    std::tie(cs.schneider_r_targeted_mean, cs.schneider_r_targeted_std) =
        typed_hrg::detail::mean_and_std(r_targ);
    std::tie(cs.schneider_r_random_mean, cs.schneider_r_random_std) =
        typed_hrg::detail::mean_and_std(r_rand);
    std::tie(cs.percolation_pc_mean, cs.percolation_pc_std) =
        typed_hrg::detail::mean_and_std(pcs);
    std::tie(cs.gmcc_survival_mean, cs.gmcc_survival_std) =
        typed_hrg::detail::mean_and_std(gmccs);
    std::tie(cs.lifeline_reach_mean, cs.lifeline_reach_std) =
        typed_hrg::detail::mean_and_std(lreach);
    std::tie(cs.mean_ricci_mean, cs.mean_ricci_std) =
        typed_hrg::detail::mean_and_std(riccis);
    std::tie(cs.l1_tv_distance_mean, cs.l1_tv_distance_std) =
        typed_hrg::detail::mean_and_std(tvs);
    std::tie(cs.nac_refusal_rate_mean, cs.nac_refusal_rate_std) =
        typed_hrg::detail::mean_and_std(nac_ref_rates);
    std::tie(cs.enclave_isolation_rate_mean, cs.enclave_isolation_rate_std) =
        typed_hrg::detail::mean_and_std(enclaves);
    cs.mean_nodes = ns > 0 ? sum_n / static_cast<double>(ns) : 0.0;
    cs.mean_edges = ns > 0 ? sum_e / static_cast<double>(ns) : 0.0;
    return cs;
  };

  auto run_cfg_regime = [&](double bb, double dp, double lb, bool ablate) {
    std::vector<TypedGraph> gs;
    std::vector<double> nacs(n_samples, 0.0);
    gs.reserve(n_samples);
    for (std::size_t s = 0; s < n_samples; ++s) {
      typed_hrg::ProceduralOptions po{};
      po.seed = seed + s * 1009ULL;
      po.target_nodes = tnodes;
      po.bridge_boost = bb;
      po.dendritic_penalty = dp;
      po.lifeline_boost = lb;
      po.purpose = purpose;
      po.ablate_positive_ricci_bridges = ablate;
      gs.push_back(sample_resilient_city(cfg_grammar, po).graph);
    }
    return summarize_samples(gs, nacs);
  };

  rep.bridge_ablated = run_cfg_regime(-2.5, -2.5, -2.0, true);
  rep.cfg_baseline = run_cfg_regime(0.0, 0.0, 0.0, false);
  rep.cfg_constructive = run_cfg_regime(2.5, 2.5, 2.0, false);

  {
    std::vector<TypedGraph> gs;
    std::vector<double> nacs;
    gs.reserve(n_samples);
    nacs.reserve(n_samples);
    for (std::size_t s = 0; s < n_samples; ++s) {
      ContextProceduralOptions co{};
      co.seed = seed + s * 1009ULL;
      co.target_nodes = tnodes;
      co.bridge_boost = 2.0;
      co.dendritic_penalty = 2.5;
      co.lifeline_boost = 1.75;
      co.enable_context_adaptive_tilting = true;
      co.ctx_lifeline_adapt = 2.5;
      co.ctx_cut_adapt = 2.75;
      co.ctx_diversity_adapt = 2.25;
      co.l1_fidelity_weight = 1.5;
      co.enforce_nacs = true;
      co.purpose = purpose;
      ContextProceduralResult pr = sample_context_dpo_city(csg_model, co);
      gs.push_back(std::move(pr.graph));
      nacs.push_back(pr.nac_refusal_rate);
    }
    rep.csg_dpo_nac_constructive = summarize_samples(gs, nacs);
  }

  rep.delta_r_targ_vs_ablated =
      rep.csg_dpo_nac_constructive.schneider_r_targeted_mean -
      rep.bridge_ablated.schneider_r_targeted_mean;
  rep.delta_pc_vs_ablated =
      rep.csg_dpo_nac_constructive.percolation_pc_mean -
      rep.bridge_ablated.percolation_pc_mean;
  rep.delta_gmcc_vs_ablated =
      rep.csg_dpo_nac_constructive.gmcc_survival_mean -
      rep.bridge_ablated.gmcc_survival_mean;
  rep.delta_lifeline_vs_ablated =
      rep.csg_dpo_nac_constructive.lifeline_reach_mean -
      rep.bridge_ablated.lifeline_reach_mean;
  rep.delta_enclave_vs_ablated =
      rep.csg_dpo_nac_constructive.enclave_isolation_rate_mean -
      rep.bridge_ablated.enclave_isolation_rate_mean;

  rep.delta_r_targ_vs_cfg_base =
      rep.csg_dpo_nac_constructive.schneider_r_targeted_mean -
      rep.cfg_baseline.schneider_r_targeted_mean;
  rep.delta_pc_vs_cfg_base =
      rep.csg_dpo_nac_constructive.percolation_pc_mean -
      rep.cfg_baseline.percolation_pc_mean;
  rep.delta_gmcc_vs_cfg_base =
      rep.csg_dpo_nac_constructive.gmcc_survival_mean -
      rep.cfg_baseline.gmcc_survival_mean;
  rep.delta_lifeline_vs_cfg_base =
      rep.csg_dpo_nac_constructive.lifeline_reach_mean -
      rep.cfg_baseline.lifeline_reach_mean;
  rep.delta_enclave_vs_cfg_base =
      rep.csg_dpo_nac_constructive.enclave_isolation_rate_mean -
      rep.cfg_baseline.enclave_isolation_rate_mean;

  rep.delta_r_targ_vs_cfg_const =
      rep.csg_dpo_nac_constructive.schneider_r_targeted_mean -
      rep.cfg_constructive.schneider_r_targeted_mean;
  rep.delta_enclave_vs_cfg_const =
      rep.csg_dpo_nac_constructive.enclave_isolation_rate_mean -
      rep.cfg_constructive.enclave_isolation_rate_mean;
  rep.delta_l1_tv_vs_cfg_const =
      rep.csg_dpo_nac_constructive.l1_tv_distance_mean -
      rep.cfg_constructive.l1_tv_distance_mean;

  return rep;
}

}  // namespace syntaxis::context_dpo
