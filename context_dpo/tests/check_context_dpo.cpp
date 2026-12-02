// Comprehensive verification suite for syntaxis::context_dpo (ADR 0204 Tier 1).
//
// Verifies:
// 1. Exact Ehrig et al. (2006) DPO gluing conditions (Identification + Dangling),
//    two-pushout deletion + gluing, and algebraic Habel-Heckel-Taentzer NAC patterns.
// 2. Five-axis AmbientContextSignature extraction (12 coarse / 96 fine states) and
//    all 3 structural urban-resilience NAC predicates (NAC_CutBottleneck,
//    NAC_MonoFunctionalEnclave, NAC_LifelineIsolation).
// 3. Exact lossless DPO derivation replay (replay == original) across woven,
//    dendritic, hub-and-spoke, mixed-enclave, disconnected, and degenerate graphs
//    at taxonomy levels L1, L2, and L3.
// 4. Exact Dirichlet probability normalization, non-negative conditional mutual
//    information I_emp(R; C | X), Miller-Madow I_MM, synthetic zero-context vs
//    alternating-district information gain, and end-to-end graph context gain.
// 5. Causal Derivation DAG re-entrancy, acyclicity, Ehrig + ambient-context
//    parallel independence, critical-pair density, local diamond confluence,
//    Song-Havlin-Makse DAG box-covering fractal dimension, antichain parallelism,
//    and all 18 CsgDerivationFeatures.
// 6. Apples-to-apples matched-ladder prequential CFG vs CSG cross-city compression:
//    exact zero-artifact parity as alpha_ctx -> infinity and strictly positive
//    compression gain on context-coupled city pairs.
// 7. Context-sensitive constructive procedural generation with live NAC guards and
//    4-way matched-seed CFG vs CSG ablation preserving L1 type fidelity.
// 8. Bit-exact determinism across induction, features, generation, and ablation.
// 9. Compile-time and runtime Neutrality Declaration Section 3.6 Care-Ethics Firewall.

#include <syntaxis/context_dpo/context_dpo.hpp>
#include <calx/verification/check.hpp>

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <set>
#include <string>
#include <string_view>
#include <vector>

using namespace syntaxis::context_dpo;

namespace {

NodeType mk_type(Level1Family f, std::uint16_t l2 = 1, std::uint16_t l3 = 1) {
  return NodeType{static_cast<std::uint8_t>(f), l2, l3};
}

// 1. Woven mixed-use K_4 block-and-avenue resilient urban fabric.
TypedGraph make_woven_grid_city(std::size_t block_rows, std::size_t block_cols) {
  TypedGraph g{};
  auto blk_id = [block_cols](std::size_t r, std::size_t c, std::size_t slot) {
    return (r * block_cols + c) * 4 + slot;
  };
  for (std::size_t r = 0; r < block_rows; ++r) {
    for (std::size_t c = 0; c < block_cols; ++c) {
      const double ox = static_cast<double>(c) * 3.0;
      const double oy = static_cast<double>(r) * 3.0;
      g.add_node(ox, oy,
                 mk_type(Level1Family::MobilityAndInterface,
                         static_cast<std::uint16_t>(10 + (c % 3)),
                         static_cast<std::uint16_t>(100 + ((r + c) % 4))),
                 NodeAttributes{0.70, 0.90, 2});
      const bool is_life = ((r + c) % 2 == 0);
      g.add_node(ox + 1.0, oy,
                 is_life ? mk_type(Level1Family::LifelineAndMetabolicInfrastructure,
                                   static_cast<std::uint16_t>(20 + (r % 3)),
                                   static_cast<std::uint16_t>(200 + ((r + c) % 5)))
                         : mk_type(Level1Family::MobilityAndInterface,
                                   static_cast<std::uint16_t>(11 + (r % 2)),
                                   static_cast<std::uint16_t>(110 + (c % 3))),
                 is_life ? NodeAttributes{0.95, 0.45, 3} : NodeAttributes{0.75, 0.85, 2});
      g.add_node(ox, oy + 1.0,
                 mk_type(Level1Family::BuiltShelterAndActivity,
                         static_cast<std::uint16_t>(1 + (c % 4)),
                         static_cast<std::uint16_t>(10 + ((r * 3 + c) % 6))),
                 NodeAttributes{0.25, 0.30, 1});
      const bool is_civic = ((r + c) % 2 == 0);
      g.add_node(ox + 1.0, oy + 1.0,
                 is_civic ? mk_type(Level1Family::SocialAndCivicCommons,
                                    static_cast<std::uint16_t>(40 + (c % 2)),
                                    static_cast<std::uint16_t>(400 + (r % 4)))
                          : mk_type(Level1Family::EcologicalAndBlueGreenCommons,
                                    static_cast<std::uint16_t>(30 + (r % 2)),
                                    static_cast<std::uint16_t>(300 + (c % 3))),
                 is_civic ? NodeAttributes{0.85, 1.00, 3} : NodeAttributes{0.45, 1.00, 2});
    }
  }
  for (std::size_t r = 0; r < block_rows; ++r) {
    for (std::size_t c = 0; c < block_cols; ++c) {
      const std::size_t a0 = blk_id(r, c, 0);
      const std::size_t a1 = blk_id(r, c, 1);
      const std::size_t b2 = blk_id(r, c, 2);
      const std::size_t b3 = blk_id(r, c, 3);
      g.add_edge(a0, a1, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(b2, b3, EdgeKind::SpatialAdjacency, 1.0);
      g.add_edge(a0, b2, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(a1, b3, EdgeKind::LifelineService, 1.0);
      g.add_edge(a0, b3, EdgeKind::CivicInterface, 1.414);
      g.add_edge(a1, b2, EdgeKind::LifelineService, 1.414);
      if (c + 1 < block_cols) {
        const std::size_t na0 = blk_id(r, c + 1, 0);
        const std::size_t nb2 = blk_id(r, c + 1, 2);
        g.add_edge(a1, na0, EdgeKind::StreetConnectivity, 1.0);
        g.add_edge(b3, nb2, EdgeKind::BlueGreenBuffer, 1.0);
        g.add_edge(a1, nb2, EdgeKind::LifelineService, 1.414);
        g.add_edge(b3, na0, EdgeKind::CivicInterface, 1.414);
      }
      if (r + 1 < block_rows) {
        if (c == 0 || (c < block_cols - 1 && (r + c) % 2 == 0)) {
          const std::size_t sa0 = blk_id(r + 1, c, 0);
          const std::size_t sb2 = blk_id(r + 1, c, 2);
          g.add_edge(a0, sa0, EdgeKind::TransitLink, 1.0);
          g.add_edge(b2, sb2, EdgeKind::BlueGreenBuffer, 1.0);
          g.add_edge(a0, sb2, EdgeKind::CivicInterface, 1.414);
          g.add_edge(b2, sa0, EdgeKind::StreetConnectivity, 1.414);
        } else {
          const std::size_t sa1 = blk_id(r + 1, c, 1);
          const std::size_t sb3 = blk_id(r + 1, c, 3);
          g.add_edge(a1, sa1, EdgeKind::LifelineService, 1.0);
          g.add_edge(b3, sb3, EdgeKind::BlueGreenBuffer, 1.0);
          g.add_edge(a1, sb3, EdgeKind::LifelineService, 1.414);
          g.add_edge(b3, sa1, EdgeKind::CivicInterface, 1.414);
        }
      }
    }
  }
  return g;
}

// 2. Fragile dendritic cul-de-sac sprawl with mono-functional shelter pods and cut bottlenecks.
TypedGraph make_dendritic_sprawl_city(std::size_t n_branches) {
  TypedGraph g{};
  // Single trunk arterial of Mobility nodes with one distant Lifeline at root.
  const std::size_t root = g.add_node(
      0.0, 0.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure, 20, 200),
      NodeAttributes{0.95, 0.50, 3});
  std::size_t prev = root;
  for (std::size_t b = 0; b < n_branches; ++b) {
    const double bx = static_cast<double>(b + 1) * 4.0;
    const std::size_t stem = g.add_node(
        bx, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric, 50, static_cast<std::uint16_t>(500 + (b % 3))),
        NodeAttributes{0.10, 0.20, 1});
    g.add_edge(prev, stem, EdgeKind::StreetConnectivity, 1.0);
    prev = stem;

    // Long feeder chain of Parcels pushing shelter pods > 3 hops away from Lifeline.
    std::size_t tip = stem;
    for (std::size_t hop = 0; hop < 3; ++hop) {
      const std::size_t p = g.add_node(
          bx, static_cast<double>(hop + 1) * 1.5,
          mk_type(Level1Family::BoundaryAndParcelFabric, 51, static_cast<std::uint16_t>(510 + hop)),
          NodeAttributes{0.05, 0.10, 1});
      g.add_edge(tip, p, EdgeKind::SpatialAdjacency, 1.0);
      tip = p;
    }

    // Mono-functional cul-de-sac of 4 pure BuiltShelterAndActivity leaves attached by a single cut-edge!
    const std::size_t sh0 = g.add_node(
        bx, 6.0, mk_type(Level1Family::BuiltShelterAndActivity, 1, 10),
        NodeAttributes{0.20, 0.20, 1});
    g.add_edge(tip, sh0, EdgeKind::StreetConnectivity, 1.0);
    for (std::size_t s = 1; s < 4; ++s) {
      const std::size_t sh = g.add_node(
          bx + static_cast<double>(s) * 0.6, 7.0,
          mk_type(Level1Family::BuiltShelterAndActivity, 1, static_cast<std::uint16_t>(10 + s)),
          NodeAttributes{0.20, 0.20, 1});
      g.add_edge(sh0, sh, EdgeKind::SpatialAdjacency, 1.0);
    }
  }
  return g;
}

// 3. Hub-and-spoke civic-transit city.
TypedGraph make_hub_and_spoke_city(std::size_t n_spokes) {
  TypedGraph g{};
  const std::size_t hub_m = g.add_node(0.0, 0.0, mk_type(Level1Family::MobilityAndInterface, 10, 100));
  const std::size_t hub_l = g.add_node(1.0, 0.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure, 20, 200));
  const std::size_t hub_c = g.add_node(0.5, 1.0, mk_type(Level1Family::SocialAndCivicCommons, 40, 400));
  g.add_edge(hub_m, hub_l, EdgeKind::LifelineService, 1.0);
  g.add_edge(hub_m, hub_c, EdgeKind::CivicInterface, 1.0);
  g.add_edge(hub_l, hub_c, EdgeKind::LifelineService, 1.0);

  for (std::size_t k = 0; k < n_spokes; ++k) {
    const double ang = 6.283185307179586 * static_cast<double>(k) / static_cast<double>(n_spokes);
    const double cs = std::cos(ang);
    const double sn = std::sin(ang);
    const std::size_t n1 = g.add_node(3.0 * cs, 3.0 * sn, mk_type(Level1Family::MobilityAndInterface, 11, 110));
    const std::size_t n2 = g.add_node(5.0 * cs, 5.0 * sn, mk_type(Level1Family::BuiltShelterAndActivity, 1, 11));
    const std::size_t n3 = g.add_node(6.5 * cs, 6.5 * sn, mk_type(Level1Family::BuiltShelterAndActivity, 2, 12));
    const std::size_t n4 = g.add_node(5.0 * cs - 0.8 * sn, 5.0 * sn + 0.8 * cs,
                                      mk_type(Level1Family::EcologicalAndBlueGreenCommons, 30, 300));
    g.add_edge(hub_m, n1, EdgeKind::TransitLink, 1.0);
    g.add_edge(n1, n2, EdgeKind::StreetConnectivity, 1.0);
    g.add_edge(n2, n3, EdgeKind::SpatialAdjacency, 1.0);
    g.add_edge(n1, n4, EdgeKind::BlueGreenBuffer, 1.0);
    g.add_edge(n2, n4, EdgeKind::BlueGreenBuffer, 1.0);
  }
  return g;
}

// 4. Mixed core-enclave city combining a resilient woven mixed-use core with
// fragile dendritic mono-functional residential enclaves (ideal for 4-way ablation!).
TypedGraph make_mixed_core_enclave_city() {
  TypedGraph g = make_woven_grid_city(3, 3);  // 36 woven core nodes
  // Attach 4 fragile dendritic mono-functional shelter enclaves onto core boundary nodes.
  const std::array<std::size_t, 4> anchors = {0, 8, 24, 32};
  for (std::size_t a = 0; a < anchors.size(); ++a) {
    const std::size_t anc = anchors[a];
    const double ax = g.nodes[anc].x + (a % 2 == 0 ? -4.0 : 4.0);
    const double ay = g.nodes[anc].y + (a < 2 ? -4.0 : 4.0);
    const std::size_t f1 = g.add_node(ax, ay, mk_type(Level1Family::BoundaryAndParcelFabric, 50, 500));
    const std::size_t f2 = g.add_node(ax + 1.0, ay, mk_type(Level1Family::BoundaryAndParcelFabric, 50, 501));
    const std::size_t f3 = g.add_node(ax + 2.0, ay, mk_type(Level1Family::BoundaryAndParcelFabric, 50, 502));
    g.add_edge(anc, f1, EdgeKind::StreetConnectivity, 1.0);
    g.add_edge(f1, f2, EdgeKind::SpatialAdjacency, 1.0);
    g.add_edge(f2, f3, EdgeKind::SpatialAdjacency, 1.0);

    // Mono-functional 5-node shelter cul-de-sac leaf attached to f3 by single cut edge.
    const std::size_t s0 = g.add_node(ax + 3.0, ay, mk_type(Level1Family::BuiltShelterAndActivity, 2, 20));
    g.add_edge(f3, s0, EdgeKind::StreetConnectivity, 1.0);
    for (std::size_t j = 1; j < 5; ++j) {
      const std::size_t sj = g.add_node(
          ax + 3.0 + 0.5 * static_cast<double>(j), ay + 0.8,
          mk_type(Level1Family::BuiltShelterAndActivity, 2, static_cast<std::uint16_t>(20 + j)));
      g.add_edge(s0, sj, EdgeKind::SpatialAdjacency, 1.0);
    }
  }
  return g;
}

// 4b. Mixed core-periphery city (matching Paper 5A benchmark): 3x3 woven core
// (36 nodes) + 6 peripheral dendritic cul-de-sacs (36 nodes) sharing the core
// L1 functional families so all 4 ablation regimes grow cleanly and preserve L1 mix.
TypedGraph make_mixed_core_periphery_city() {
  TypedGraph g = make_woven_grid_city(3, 3);
  const std::array<std::size_t, 6> anchors = {0, 9, 12, 21, 24, 35};
  for (std::size_t b = 0; b < anchors.size(); ++b) {
    const std::size_t anchor = anchors[b];
    const double bx = g.nodes[anchor].x;
    const double by = g.nodes[anchor].y;
    const double dx = (bx < 2.5) ? -1.2 : 1.2;
    const double dy = (by < 2.5) ? -1.2 : 1.2;
    std::size_t prev = anchor;
    for (std::size_t s = 0; s < 3; ++s) {
      const std::size_t mob = g.add_node(
          bx + dx * static_cast<double>(s + 1),
          by + dy * static_cast<double>(s + 1),
          mk_type(Level1Family::MobilityAndInterface, 11, 110),
          NodeAttributes{0.5, 0.7, 1});
      g.add_edge(prev, mob, EdgeKind::StreetConnectivity, 1.0);
      const std::size_t sh = g.add_node(
          bx + dx * static_cast<double>(s + 1) + 0.5,
          by + dy * static_cast<double>(s + 1) - 0.5,
          mk_type(Level1Family::BuiltShelterAndActivity, 2, 20),
          NodeAttributes{0.1, 0.2, 1});
      g.add_edge(mob, sh, EdgeKind::SpatialAdjacency, 1.0);
      prev = mob;
    }
  }
  return g;
}

// 5. Context-dependent alternating-district urban corridor:
// Identical boundary interface (a single Mobility node!) spawns two completely
// different district productions depending on its ambient 2-hop neighborhood:
// - Even stations sit in a high-degree Lifeline+Civic+Eco mixed ambient zone ->
//   attach a mixed-use triangulated Courtyard (Mobility + Lifeline + Shelter + Civic).
// - Odd stations sit in a low-degree mono-functional Parcel/Mobility zone ->
//   attach a mono-functional Shelter cul-de-sac (4 Shelter nodes).
TypedGraph make_alternating_context_city(std::size_t n_stations, double x_offset = 0.0) {
  TypedGraph g{};
  std::vector<std::size_t> stations;
  stations.reserve(n_stations);

  for (std::size_t i = 0; i < n_stations; ++i) {
    const double x = x_offset + static_cast<double>(i) * 8.0;
    const std::size_t st = g.add_node(x, 0.0, mk_type(Level1Family::MobilityAndInterface, 10, 100));
    stations.push_back(st);
    if (i > 0) {
      // Long 3-hop parcel/mobility buffer between stations so adjacent stations do not
      // bleed ambient 2-hop lifelines into one another!
      const std::size_t b1 = g.add_node(x - 6.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric, 50, 500));
      const std::size_t b2 = g.add_node(x - 4.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric, 50, 500));
      const std::size_t b3 = g.add_node(x - 2.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric, 50, 500));
      g.add_edge(stations[i - 1], b1, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(b1, b2, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(b2, b3, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(b3, st, EdgeKind::StreetConnectivity, 1.0);
    }

    if (i % 2 == 0) {
      // Rich ambient context around station `st`: Lifeline + Civic + Ecological directly
      // attached to `st` (gives high degree + lifeline_present + bluegreen + >=3 families).
      const std::size_t al = g.add_node(x - 0.8, -1.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure, 20, 200));
      const std::size_t ac = g.add_node(x, -1.2, mk_type(Level1Family::SocialAndCivicCommons, 40, 400));
      const std::size_t ae = g.add_node(x + 0.8, -1.0, mk_type(Level1Family::EcologicalAndBlueGreenCommons, 30, 300));
      g.add_edge(st, al, EdgeKind::LifelineService, 1.0);
      g.add_edge(st, ac, EdgeKind::CivicInterface, 1.0);
      g.add_edge(st, ae, EdgeKind::BlueGreenBuffer, 1.0);
      g.add_edge(al, ac, EdgeKind::LifelineService, 1.0);
      g.add_edge(ac, ae, EdgeKind::BlueGreenBuffer, 1.0);

      // Context-dependent attached leaf pod A: mixed triangulated courtyard (4 nodes).
      const std::size_t p0 = g.add_node(x, 2.0, mk_type(Level1Family::BuiltShelterAndActivity, 1, 10));
      const std::size_t p1 = g.add_node(x + 1.0, 2.0, mk_type(Level1Family::SocialAndCivicCommons, 40, 400));
      const std::size_t p2 = g.add_node(x, 3.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure, 20, 200));
      const std::size_t p3 = g.add_node(x + 1.0, 3.0, mk_type(Level1Family::EcologicalAndBlueGreenCommons, 30, 300));
      g.add_edge(st, p0, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(p0, p1, EdgeKind::CivicInterface, 1.0);
      g.add_edge(p0, p2, EdgeKind::LifelineService, 1.0);
      g.add_edge(p1, p2, EdgeKind::LifelineService, 1.0);
      g.add_edge(p1, p3, EdgeKind::BlueGreenBuffer, 1.0);
      g.add_edge(p2, p3, EdgeKind::BlueGreenBuffer, 1.0);
    } else {
      // Sparse mono-functional ambient context around station `st` (only parcels + mobility).
      // Context-dependent attached leaf pod B: pure 4-node shelter enclave.
      const std::size_t s0 = g.add_node(x, 2.0, mk_type(Level1Family::BuiltShelterAndActivity, 1, 10));
      const std::size_t s1 = g.add_node(x - 0.8, 3.0, mk_type(Level1Family::BuiltShelterAndActivity, 1, 10));
      const std::size_t s2 = g.add_node(x, 3.2, mk_type(Level1Family::BuiltShelterAndActivity, 1, 10));
      const std::size_t s3 = g.add_node(x + 0.8, 3.0, mk_type(Level1Family::BuiltShelterAndActivity, 1, 10));
      g.add_edge(st, s0, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(s0, s1, EdgeKind::SpatialAdjacency, 1.0);
      g.add_edge(s0, s2, EdgeKind::SpatialAdjacency, 1.0);
      g.add_edge(s0, s3, EdgeKind::SpatialAdjacency, 1.0);
    }
  }
  return g;
}

// Helper: construct a minimal synthetic ContextCsgModel directly from exact
// (nt=0, ctx_coarse, rule_id) counts for analytic information-theory checks.
ContextCsgModel make_synthetic_csg_model(
    const std::vector<std::tuple<std::uint32_t, std::uint32_t, std::size_t>>& ctx_rule_counts,
    double alpha_ctx = 2.0) {
  TypedHRG gr{};
  gr.level = 1;
  gr.source_node_count = 100;
  gr.axiom_nonterminal = 0;

  Nonterminal nt{};
  nt.id = 0;
  nt.rank = 1;
  nt.port_node_types = {mk_type(Level1Family::MobilityAndInterface, 0, 0)};
  nt.port_types = {nt.port_node_types[0].port_code(1)};
  gr.nonterminals.push_back(nt);
  gr.rules_by_nt.emplace_back();

  std::map<std::uint32_t, std::size_t> rule_totals;
  std::size_t grand_total = 0;
  std::uint32_t max_rid = 0;
  for (const auto& [c, rid, cnt] : ctx_rule_counts) {
    (void)c;
    rule_totals[rid] += cnt;
    grand_total += cnt;
    if (rid > max_rid) max_rid = rid;
  }

  for (std::uint32_t rid = 0; rid <= max_rid; ++rid) {
    HRGRule r{};
    r.id = rid;
    r.lhs_nonterminal = 0;
    r.boundary_rank = 1;
    r.external_ports = {0};
    r.count = rule_totals[rid];
    r.probability =
        grand_total > 0 ? static_cast<double>(r.count) / static_cast<double>(grand_total) : 0.0;
    r.rule_mdl_bits = 4.0;
    r.canonical_key = "SYNTH_R_" + std::to_string(rid);
    gr.rules.push_back(r);
    gr.rules_by_nt[0].push_back(rid);
  }

  std::vector<DpoRule> dpo_rules;
  for (std::uint32_t rid = 0; rid <= max_rid; ++rid) {
    dpo_rules.push_back(make_dpo_rule_from_hrg(gr, rid));
  }

  CausalDerivationDag dag{};
  std::size_t sid = 0;
  for (const auto& [c, rid, cnt] : ctx_rule_counts) {
    for (std::size_t k = 0; k < cnt; ++k) {
      DpoDerivationStep st{};
      st.exec_step_id = sid++;
      st.nonterminal_id = 0;
      st.rule_id = rid;
      // Encode c in [0..11] into AmbientContextSignature fields cleanly.
      st.context.ambient_degree_regime = static_cast<std::uint8_t>(c % 3u);
      st.context.ambient_family_diversity = (((c / 3u) % 2u) != 0u);
      st.context.ambient_lifeline_present = (((c / 6u) % 2u) != 0u);
      dag.steps.push_back(st);
    }
  }

  std::array<double, TypeLattice::kLevel1Count> emp_l1{0.25, 0.25, 0.15, 0.15, 0.10, 0.10};
  return build_context_csg_model(gr, dpo_rules, dag, emp_l1, alpha_ctx);
}

}  // namespace

int main() {
  calx::verification::Suite s;

  // ==========================================================================
  // 1. Exact Ehrig DPO Gluing Conditions, Pushout Complement & Algebraic NACs
  // ==========================================================================
  {
    // Build a general DPO rule that replaces a fragile degree-2 bridge vertex v1
    // between two Mobility ports (0, 2) with a redundant 2-node triangulated patch.
    DpoRule rule{};
    rule.id = 0;
    rule.level = 1;
    rule.boundary_rank = 2;
    rule.enabled_nac_mask = kNacNone;  // isolate pure algebraic gluing first

    const NodeType t_mob = mk_type(Level1Family::MobilityAndInterface, 1, 1);
    const NodeType t_sh = mk_type(Level1Family::BuiltShelterAndActivity, 1, 1);
    const NodeType t_civ = mk_type(Level1Family::SocialAndCivicCommons, 1, 1);

    // L: 0(Mob) -- 1(Shelter) -- 2(Mob)
    rule.L.add_node(0.0, 0.0, t_mob);
    rule.L.add_node(1.0, 0.0, t_sh);
    rule.L.add_node(2.0, 0.0, t_mob);
    rule.L.add_edge(0, 1, EdgeKind::StreetConnectivity, 1.0);
    rule.L.add_edge(1, 2, EdgeKind::StreetConnectivity, 1.0);

    // K: {0(Mob), 2(Mob)} (vertex 1 and edges (0,1), (1,2) deleted!)
    rule.K.add_node(0.0, 0.0, t_mob);
    rule.K.add_node(2.0, 0.0, t_mob);
    rule.l_node_map = {0, 2};

    // R: {0(Mob), 1(Mob), 2(Shelter), 3(Civic)} with 4-cycle + chord
    rule.R.add_node(0.0, 0.0, t_mob);
    rule.R.add_node(2.0, 0.0, t_mob);
    rule.R.add_node(0.0, 1.0, t_sh);
    rule.R.add_node(0.0, -1.0, t_civ);
    rule.R.add_edge(0, 2, EdgeKind::StreetConnectivity, 1.0);
    rule.R.add_edge(1, 2, EdgeKind::StreetConnectivity, 1.0);
    rule.R.add_edge(0, 3, EdgeKind::CivicInterface, 1.0);
    rule.R.add_edge(1, 3, EdgeKind::CivicInterface, 1.0);
    rule.R.add_edge(2, 3, EdgeKind::CivicInterface, 1.0);
    rule.r_node_map = {0, 1};

    // Host graph G1: valid pushout complement (vertex 1 has NO external dangling edges).
    TypedGraph g1{};
    g1.add_node(0.0, 0.0, t_mob);   // 0
    g1.add_node(1.0, 0.0, t_sh);    // 1 (to be deleted)
    g1.add_node(2.0, 0.0, t_mob);   // 2
    g1.add_node(1.0, 3.0, t_civ);   // 3 (ambient neighbor of 0 and 2)
    g1.add_edge(0, 1, EdgeKind::StreetConnectivity, 1.0);
    g1.add_edge(1, 2, EdgeKind::StreetConnectivity, 1.0);
    g1.add_edge(0, 3, EdgeKind::CivicInterface, 1.0);
    g1.add_edge(2, 3, EdgeKind::CivicInterface, 1.0);

    const DpoMatch m_valid{{0, 1, 2}};
    const DpoGluingCheck gc_ok = verify_dpo_gluing_condition(g1, rule, m_valid);
    s.require("dpo gluing (valid span): morphism, identification, and dangling all pass",
              gc_ok.valid && gc_ok.morphism_valid && gc_ok.identification_ok &&
                  gc_ok.dangling_ok && !rule.is_pure_expansion());

    const DpoApplyResult res_ok = apply_dpo_step(g1, rule, m_valid);
    s.require("dpo pushout (valid span): deletes 1 node, glues 2 nodes and 5 edges cleanly",
              res_ok.receipt.gluing_valid && res_ok.receipt.deleted_host_nodes.size() == 1 &&
                  res_ok.receipt.added_nodes.size() == 2 &&
                  res_ok.receipt.added_edges.size() == 5 &&
                  res_ok.graph.node_count() == 5 && res_ok.graph.edge_count() == 7);

    // Check ambient vertex 3 and its edges (0,3) and (2,3) survived pushout intact!
    const std::size_t out0 = res_ok.receipt.host_to_out[0];
    const std::size_t out2 = res_ok.receipt.host_to_out[2];
    const std::size_t out3 = res_ok.receipt.host_to_out[3];
    s.require("dpo pushout (valid span): preserved ambient edges intact and deleted vertex mapped to kNoNode",
              res_ok.receipt.host_to_out[1] == kNoNode &&
                  res_ok.graph.has_edge(out0, out3) && res_ok.graph.has_edge(out2, out3));

    // Dangling Condition violation: add extra edge (1, 3) not in m(E_L)!
    TypedGraph g_dang = g1;
    g_dang.add_edge(1, 3, EdgeKind::CivicInterface, 1.0);
    const DpoGluingCheck gc_dang = verify_dpo_gluing_condition(g_dang, rule, m_valid);
    s.require("dpo gluing (dangling violation): detects dangling edge on deleted vertex 1",
              !gc_dang.valid && gc_dang.morphism_valid && gc_dang.identification_ok &&
                  !gc_dang.dangling_ok && gc_dang.dangling_vertices.size() == 1 &&
                  gc_dang.dangling_vertices[0] == 1);

    const DpoApplyResult res_dang = apply_dpo_step(g_dang, rule, m_valid);
    s.require("dpo pushout (dangling violation): refuses rewrite and preserves host graph",
              !res_dang.receipt.gluing_valid &&
                  res_dang.graph.equals_typed(g_dang, 3, true));

    // Identification Condition violation (Ehrig Example 3.10):
    // L = cherry 0--1, 0--2; K = {0, 2} with edge 0--2 preserved; vertex 1 & edge 0--1 deleted.
    // Match m = [0, 2, 2] maps deleted vertex 1 onto preserved vertex 2 (valid homomorphism!).
    DpoRule r_id{};
    r_id.level = 1;
    r_id.enabled_nac_mask = kNacNone;
    r_id.L.add_node(0.0, 0.0, t_mob);
    r_id.L.add_node(1.0, 0.0, t_mob);
    r_id.L.add_node(2.0, 0.0, t_mob);
    r_id.L.add_edge(0, 1, EdgeKind::StreetConnectivity, 1.0);
    r_id.L.add_edge(0, 2, EdgeKind::StreetConnectivity, 1.0);
    r_id.K.add_node(0.0, 0.0, t_mob);
    r_id.K.add_node(2.0, 0.0, t_mob);
    r_id.K.add_edge(0, 1, EdgeKind::StreetConnectivity, 1.0);
    r_id.l_node_map = {0, 2};
    r_id.R = r_id.K;
    r_id.r_node_map = {0, 1};

    TypedGraph g_id{};
    g_id.add_node(0.0, 0.0, t_mob);
    g_id.add_node(1.0, 0.0, t_mob);
    g_id.add_edge(0, 1, EdgeKind::StreetConnectivity, 1.0);

    const DpoMatch m_id{{0, 1, 1}};
    const DpoGluingCheck gc_id = verify_dpo_gluing_condition(g_id, r_id, m_id);
    s.require("dpo gluing (identification violation): rejects non-injective match on deleted element",
              !gc_id.valid && gc_id.morphism_valid && !gc_id.identification_ok &&
                  gc_id.dangling_ok && !gc_id.identification_violations.empty());

    const DpoApplyResult res_id = apply_dpo_step(g_id, r_id, m_id);
    s.require("dpo pushout (identification violation): refuses rewrite and preserves host graph",
              !res_id.receipt.gluing_valid && res_id.graph.equals_typed(g_id, 3, true));

    // Non-injective match on TWO PRESERVED interface vertices (both in K) IS allowed by Ehrig!
    DpoRule r_noninj_k{};
    r_noninj_k.level = 1;
    r_noninj_k.enabled_nac_mask = kNacNone;
    r_noninj_k.L.add_node(0.0, 0.0, t_mob);
    r_noninj_k.L.add_node(1.0, 0.0, t_mob);
    r_noninj_k.K = r_noninj_k.L;
    r_noninj_k.R = r_noninj_k.L;
    r_noninj_k.l_node_map = {0, 1};
    r_noninj_k.r_node_map = {0, 1};
    const DpoGluingCheck gc_nk = verify_dpo_gluing_condition(g_id, r_noninj_k, DpoMatch{{0, 0}});
    s.require("dpo gluing (non-injective on K): permitted when both colliding vertices lie in K",
              gc_nk.valid && gc_nk.identification_ok && gc_nk.dangling_ok);

    // Morphism validation: wrong node type, wrong edge kind, missing edge.
    const DpoGluingCheck gc_bad_type = verify_dpo_gluing_condition(g1, rule, DpoMatch{{0, 3, 2}}, true, true);
    s.require("dpo gluing (morphism check): rejects node type mismatch when check_types=true",
              !gc_bad_type.valid && !gc_bad_type.morphism_valid);

    TypedGraph g_bad_ek = g1;
    g_bad_ek.edges[0].kind = EdgeKind::BlueGreenBuffer;
    const DpoGluingCheck gc_ek_strict = verify_dpo_gluing_condition(g_bad_ek, rule, m_valid, true, true);
    const DpoGluingCheck gc_ek_relax = verify_dpo_gluing_condition(g_bad_ek, rule, m_valid, true, false);
    s.require("dpo gluing (edge kind check): rejects kind mismatch strictly, passes when relaxed",
              !gc_ek_strict.valid && gc_ek_relax.valid);

    // Algebraic Habel-Heckel-Taentzer NACPattern test (forbid Lifeline neighbor of vertex 0).
    NacPattern nac_p{};
    nac_p.name = "ForbidAdjacentLifeline";
    nac_p.level = 1;
    nac_p.forbidden = rule.L;
    const std::size_t n_forb =
        nac_p.forbidden.add_node(-1.0, 0.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure));
    nac_p.forbidden.add_edge(0, n_forb, EdgeKind::LifelineService, 1.0);
    nac_p.l_to_n_map = {0, 1, 2};

    DpoRule rule_with_nac = rule;
    rule_with_nac.nacs.push_back(nac_p);

    DpoApplyOptions aopt{};
    aopt.enforce_nacs = true;
    const DpoApplyResult r_nac_ok = apply_dpo_step(g1, rule_with_nac, m_valid, aopt);
    s.require("algebraic NAC pattern: passes when forbidden subgraph extension is absent",
              !nac_pattern_violated(g1, rule_with_nac, m_valid, nac_p) &&
                  r_nac_ok.receipt.nac_passed && r_nac_ok.graph.node_count() == 5);

    TypedGraph g_with_forb = g1;
    const std::size_t lf_id =
        g_with_forb.add_node(-1.0, 0.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure));
    g_with_forb.add_edge(0, lf_id, EdgeKind::LifelineService, 1.0);
    const DpoApplyResult r_nac_block = apply_dpo_step(g_with_forb, rule_with_nac, m_valid, aopt);
    s.require("algebraic NAC pattern: blocks rewrite when forbidden extension q: N -> G exists",
              nac_pattern_violated(g_with_forb, rule_with_nac, m_valid, nac_p) &&
                  !r_nac_block.receipt.nac_passed &&
                  r_nac_block.graph.equals_typed(g_with_forb, 3, true));
  }

  // ==========================================================================
  // 2. Five-Axis AmbientContextSignature & All 3 Urban-Resilience NACs
  // ==========================================================================
  {
    // Verify exact discrete code ranges and bijection across all 12 coarse & 96 fine states.
    std::set<std::uint32_t> coarse_set;
    std::set<std::uint32_t> fine_set;
    for (std::uint8_t p = 0; p < 4; ++p) {
      for (int l = 0; l < 2; ++l) {
        for (int b = 0; b < 2; ++b) {
          for (std::uint8_t d = 0; d < 3; ++d) {
            for (int m = 0; m < 2; ++m) {
              AmbientContextSignature sig{};
              sig.parent_nt_class = p;
              sig.ambient_lifeline_present = (l != 0);
              sig.ambient_bluegreen_present = (b != 0);
              sig.ambient_degree_regime = d;
              sig.ambient_family_diversity = (m != 0);
              coarse_set.insert(sig.ctx_coarse());
              fine_set.insert(sig.ctx_fine());
            }
          }
        }
      }
    }
    s.require("ambient context codes: exact 12 coarse and 96 fine bijective discrete states",
              coarse_set.size() == AmbientContextSignature::kNumCoarseContexts &&
                  fine_set.size() == AmbientContextSignature::kNumFineContexts &&
                  *coarse_set.rbegin() == 11u && *fine_set.rbegin() == 95u);

    s.require("parent_rank_bucket: exact 0..3 mapping for ranks 0, 1, 2, 3+",
              parent_rank_bucket(0) == 0u && parent_rank_bucket(1) == 1u &&
                  parent_rank_bucket(2) == 2u && parent_rank_bucket(3) == 3u &&
                  parent_rank_bucket(7) == 3u);

    // Construct a controlled chain + star graph to verify all 5 ambient context axes.
    TypedGraph gh{};
    // 0: Parcel, 1: Parcel, 2: Ecological, 3: Lifeline (distance 3 from 0, distance 2 from 1!)
    gh.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));       // 0
    gh.add_node(1.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));       // 1
    gh.add_node(2.0, 0.0, mk_type(Level1Family::EcologicalAndBlueGreenCommons)); // 2
    gh.add_node(3.0, 0.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure)); // 3
    gh.add_edge(0, 1, EdgeKind::StreetConnectivity, 1.0);
    gh.add_edge(1, 2, EdgeKind::BlueGreenBuffer, 1.0);
    gh.add_edge(2, 3, EdgeKind::LifelineService, 1.0);

    const AmbientContextSignature c0 = extract_ambient_context(gh, {0}, 1u);
    s.require("ambient context (node 0): 2-hop sees Eco but NOT Lifeline at 3 hops, deg regime 0",
              c0.parent_nt_class == 1u && !c0.ambient_lifeline_present &&
                  c0.ambient_bluegreen_present && c0.ambient_degree_regime == 0u &&
                  !c0.ambient_family_diversity && std::fabs(c0.mean_ext_deg - 1.0) < 1e-12);

    const AmbientContextSignature c1 = extract_ambient_context(gh, {1}, 2u);
    s.require("ambient context (node 1): 2-hop sees Lifeline, Eco, Parcel (>=3 families)",
              c1.parent_nt_class == 2u && c1.ambient_lifeline_present &&
                  c1.ambient_bluegreen_present && c1.ambient_family_diversity &&
                  c1.ambient_family_count == 3u && c1.ambient_degree_regime == 0u);

    // Raise degree of node 1 to 3 (medium regime 1) and then to 5 (high regime 2).
    const std::size_t n4 = gh.add_node(1.0, 1.0, mk_type(Level1Family::MobilityAndInterface));
    gh.add_edge(1, n4, EdgeKind::StreetConnectivity, 1.0);
    const AmbientContextSignature c1_med = extract_ambient_context(gh, {1}, 2u);
    s.require("ambient context (degree regime 1): mean_ext_deg=3.0 maps to medium regime 1",
              c1_med.ambient_degree_regime == 1u && std::fabs(c1_med.mean_ext_deg - 3.0) < 1e-12);

    const std::size_t n5 = gh.add_node(1.0, -1.0, mk_type(Level1Family::SocialAndCivicCommons));
    const std::size_t n6 = gh.add_node(0.5, 1.0, mk_type(Level1Family::BuiltShelterAndActivity));
    gh.add_edge(1, n5, EdgeKind::CivicInterface, 1.0);
    gh.add_edge(1, n6, EdgeKind::StreetConnectivity, 1.0);
    const AmbientContextSignature c1_hi = extract_ambient_context(gh, {1}, 3u);
    s.require("ambient context (degree regime 2): mean_ext_deg=5.0 maps to high woven regime 2",
              c1_hi.ambient_degree_regime == 2u && std::fabs(c1_hi.mean_ext_deg - 5.0) < 1e-12);

    // Build controlled test host & rules for all 3 urban-resilience NAC predicates!
    // Host: 0(Mob) -- 1(Parcel) -- 2(Parcel) -- 3(Parcel) -- 4(Parcel)
    // Node 4 is 4 hops from Mobility node 0, degree 1 (fragile regime 0), mono-functional!
    TypedGraph g_frag{};
    g_frag.add_node(0.0, 0.0, mk_type(Level1Family::MobilityAndInterface));
    for (int i = 1; i <= 4; ++i) {
      g_frag.add_node(static_cast<double>(i), 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
      g_frag.add_edge(static_cast<std::size_t>(i - 1), static_cast<std::size_t>(i),
                      EdgeKind::SpatialAdjacency, 1.0);
    }

    // Fragile rule: rank-1 mono-functional 4-shelter leaf attached to Parcel port.
    DpoRule r_fragile{};
    r_fragile.level = 1;
    r_fragile.boundary_rank = 1;
    r_fragile.is_leaf = true;
    r_fragile.L.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_fragile.K = r_fragile.L;
    r_fragile.R = r_fragile.L;
    r_fragile.l_node_map = {0};
    r_fragile.r_node_map = {0};
    for (int s_i = 0; s_i < 4; ++s_i) {
      const std::size_t rv =
          r_fragile.R.add_node(1.0 + 0.5 * s_i, 1.0, mk_type(Level1Family::BuiltShelterAndActivity));
      if (s_i == 0) r_fragile.R.add_edge(0, rv, EdgeKind::StreetConnectivity, 1.0);
      else r_fragile.R.add_edge(1, rv, EdgeKind::SpatialAdjacency, 1.0);
    }

    const AmbientContextSignature ctx_far = extract_ambient_context(g_frag, {4}, 1u);
    const NacEvaluation ev_all3 = evaluate_structural_nacs(g_frag, r_fragile, {4}, ctx_far);
    s.require("NAC_CutBottleneck triggers on rank-1 shelter cluster in fragile ambient degree regime 0",
              ev_all3.cut_bottleneck_violated && ((ev_all3.violated_mask & kNacCutBottleneck) != 0u));
    s.require("NAC_MonoFunctionalEnclave triggers on 4-node pure shelter leaf in mono-functional ambient",
              ev_all3.mono_enclave_violated &&
                  ((ev_all3.violated_mask & kNacMonoFunctionalEnclave) != 0u));
    s.require("NAC_LifelineIsolation triggers on shelter leaf >3 hops from Lifeline/Civic/Mobility",
              ev_all3.lifeline_isolation_violated &&
                  ((ev_all3.violated_mask & kNacLifelineIsolation) != 0u) && !ev_all3.passed);

    DpoApplyOptions nac_opt{};
    nac_opt.enforce_nacs = true;
    const DpoApplyResult blocked = apply_dpo_step(g_frag, r_fragile, DpoMatch{{4}}, nac_opt);
    s.require("apply_dpo_step with enforce_nacs=true blocks triple-NAC-violating expansion",
              blocked.receipt.gluing_valid && !blocked.receipt.nac_passed &&
                  blocked.receipt.violated_nac_mask == kNacAll &&
                  blocked.graph.equals_typed(g_frag, 3, true));

    // Now test a safe multi-port mixed-use lifeline-connected alternative rule!
    DpoRule r_safe{};
    r_safe.level = 1;
    r_safe.boundary_rank = 2;
    r_safe.is_leaf = true;
    r_safe.L.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_safe.L.add_node(1.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_safe.K = r_safe.L;
    r_safe.R = r_safe.L;
    r_safe.l_node_map = {0, 1};
    r_safe.r_node_map = {0, 1};
    const std::size_t rs_sh = r_safe.R.add_node(0.5, 1.0, mk_type(Level1Family::BuiltShelterAndActivity));
    const std::size_t rs_lf = r_safe.R.add_node(0.5, 2.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure));
    const std::size_t rs_cv = r_safe.R.add_node(1.5, 1.5, mk_type(Level1Family::SocialAndCivicCommons));
    r_safe.R.add_edge(0, rs_sh, EdgeKind::StreetConnectivity, 1.0);
    r_safe.R.add_edge(1, rs_sh, EdgeKind::StreetConnectivity, 1.0);
    r_safe.R.add_edge(rs_sh, rs_lf, EdgeKind::LifelineService, 1.0);
    r_safe.R.add_edge(rs_sh, rs_cv, EdgeKind::CivicInterface, 1.0);
    r_safe.R.add_edge(rs_lf, rs_cv, EdgeKind::LifelineService, 1.0);
    r_safe.R.add_edge(1, rs_cv, EdgeKind::CivicInterface, 1.0);

    const DpoApplyResult safe_res = apply_dpo_step(g_frag, r_safe, DpoMatch{{3, 4}}, nac_opt);
    s.require("safe multi-port mixed lifeline-connected rule passes all 3 NACs cleanly",
              safe_res.receipt.gluing_valid && safe_res.receipt.nac_passed &&
                  safe_res.receipt.violated_nac_mask == kNacNone &&
                  safe_res.graph.node_count() == g_frag.node_count() + 3);

    // Check individual NAC deactivation when conditions are satisfied:
    // Attach r_fragile to node 1 (distance 1 from Mobility node 0 -> LifelineIsolation cleared!).
    const AmbientContextSignature ctx_near = extract_ambient_context(g_frag, {1}, 1u);
    const NacEvaluation ev_near = evaluate_structural_nacs(g_frag, r_fragile, {1}, ctx_near);
    s.require("NAC_LifelineIsolation passes when shelter cluster is <=3 hops from Mobility backbone",
              !ev_near.lifeline_isolation_violated && ev_near.cut_bottleneck_violated &&
                  ev_near.mono_enclave_violated);

    // Check NACs respect alternative_exists flags (no blocking if no alternative exists).
    const NacEvaluation ev_no_alt =
        evaluate_structural_nacs(g_frag, r_fragile, {4}, ctx_far, NacSpec{}, false, false, false);
    s.require("structural NACs do not fire when alternative_*_exists flags are all false",
              ev_no_alt.passed && ev_no_alt.violated_mask == kNacNone);

    // Non-shelter rule never triggers shelter-focused urban NACs.
    DpoRule r_eco{};
    r_eco.level = 1;
    r_eco.boundary_rank = 1;
    r_eco.L.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_eco.K = r_eco.L;
    r_eco.R = r_eco.L;
    r_eco.l_node_map = {0};
    r_eco.r_node_map = {0};
    const std::size_t re0 = r_eco.R.add_node(1.0, 1.0, mk_type(Level1Family::EcologicalAndBlueGreenCommons));
    r_eco.R.add_edge(0, re0, EdgeKind::BlueGreenBuffer, 1.0);
    const NacEvaluation ev_eco = evaluate_structural_nacs(g_frag, r_eco, {4}, ctx_far);
    s.require("non-shelter ecological expansion never triggers shelter NACs",
              ev_eco.passed && ev_eco.violated_mask == kNacNone);
  }

  // ==========================================================================
  // 3. Lossless DPO Derivation Replay Across Archetypes & Levels L1, L2, L3
  // ==========================================================================
  const TypedGraph woven = make_woven_grid_city(4, 3);        // 48 nodes
  const TypedGraph dendritic = make_dendritic_sprawl_city(6); // 49 nodes
  const TypedGraph hub_spoke = make_hub_and_spoke_city(10);   // 43 nodes
  const TypedGraph mixed = make_mixed_core_enclave_city();    // 68 nodes

  const std::array<std::pair<const char*, const TypedGraph*>, 4> archetypes = {{
      {"woven_grid", &woven},
      {"dendritic_sprawl", &dendritic},
      {"hub_and_spoke", &hub_spoke},
      {"mixed_core_enclave", &mixed}
  }};

  for (const auto& [name, gptr] : archetypes) {
    for (int lvl = 1; lvl <= 3; ++lvl) {
      ContextDpoOptions copt{};
      copt.hrg_options.level = lvl;
      copt.hrg_options.max_leaf_size = 5;
      copt.hrg_options.exact_edge_weights = (lvl == 3);
      const ContextDpoResult ind = induce_context_dpo(*gptr, copt);
      bool replay_gluing = false;
      const TypedGraph rep = replay_context_dpo_derivation(ind, &replay_gluing);
      s.require(std::string("lossless DPO replay (") + name + ", L" + std::to_string(lvl) + ")",
                ind.all_gluing_valid && replay_gluing &&
                    rep.equals_typed(*gptr, 3, lvl == 3));
    }
  }

  // Disconnected and degenerate (empty, 1-node, 2-node) graphs.
  {
    TypedGraph g_empty{};
    const ContextDpoResult r_empty = induce_context_dpo(g_empty);
    s.require("degenerate empty graph: induces cleanly with all_gluing_valid and finite features",
              r_empty.all_gluing_valid && extract_csg_features(r_empty).all_finite());

    TypedGraph g_one{};
    g_one.add_node(2.0, 3.0, mk_type(Level1Family::SocialAndCivicCommons, 40, 401));
    const ContextDpoResult r_one = induce_context_dpo(g_one);
    bool ok1 = false;
    const TypedGraph rep1 = replay_context_dpo_derivation(r_one, &ok1);
    s.require("degenerate 1-node graph: lossless DPO replay",
              r_one.all_gluing_valid && ok1 && rep1.equals_typed(g_one, 3));

    TypedGraph g_disc{};
    for (int c = 0; c < 3; ++c) {
      const double ox = static_cast<double>(c) * 10.0;
      const std::size_t a = g_disc.add_node(ox, 0.0, mk_type(Level1Family::MobilityAndInterface, 1, 1));
      const std::size_t b = g_disc.add_node(ox + 1.0, 0.0, mk_type(Level1Family::BuiltShelterAndActivity, 2, 2));
      const std::size_t d = g_disc.add_node(ox + 0.5, 1.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure, 3, 3));
      g_disc.add_edge(a, b, EdgeKind::StreetConnectivity, 1.0);
      g_disc.add_edge(b, d, EdgeKind::LifelineService, 1.0);
      g_disc.add_edge(a, d, EdgeKind::LifelineService, 1.0);
    }
    const ContextDpoResult r_disc = induce_context_dpo(g_disc);
    bool okd = false;
    const TypedGraph repd = replay_context_dpo_derivation(r_disc, &okd);
    s.require("disconnected 3-component graph: lossless DPO replay and finite features",
              r_disc.all_gluing_valid && okd && repd.equals_typed(g_disc, 3) &&
                  extract_csg_features(r_disc).all_finite());
  }

  // ==========================================================================
  // 4. Exact Information-Theoretic Invariants & Context Information Gain
  // ==========================================================================
  const ContextDpoResult woven_dpo = induce_context_dpo(woven);
  const ContextDpoResult dend_dpo = induce_context_dpo(dendritic);
  const ContextDpoResult mixed_dpo = induce_context_dpo(mixed);

  {
    // Exact Dirichlet normalization check (< 1e-12) across EVERY (X, c) on real induced model!
    double max_norm_err_coarse = 0.0;
    double max_norm_err_fine = 0.0;
    for (const auto& nt : mixed_dpo.model.grammar.nonterminals) {
      if (mixed_dpo.model.grammar.rules_by_nt[nt.id].empty()) continue;
      for (std::uint32_t c = 0; c < AmbientContextSignature::kNumCoarseContexts; ++c) {
        const auto dist = mixed_dpo.model.context_rule_distribution(nt.id, c, false);
        double sum = 0.0;
        for (double p : dist) sum += p;
        max_norm_err_coarse = std::max(max_norm_err_coarse, std::fabs(sum - 1.0));
      }
      for (std::uint32_t cf = 0; cf < AmbientContextSignature::kNumFineContexts; ++cf) {
        const auto dist = mixed_dpo.model.context_rule_distribution(nt.id, cf, true);
        double sum = 0.0;
        for (double p : dist) sum += p;
        max_norm_err_fine = std::max(max_norm_err_fine, std::fabs(sum - 1.0));
      }
    }
    s.check("P_CSG coarse probability normalization error across all (X, c)",
            max_norm_err_coarse, 1e-12);
    s.check("P_CSG fine probability normalization error across all (X, c)",
            max_norm_err_fine, 1e-12);

    // Non-negativity & ordering invariants across all real urban archetypes.
    for (const auto& [label, res_ptr] : std::array<std::pair<const char*, const ContextDpoResult*>, 3>{{
             {"woven", &woven_dpo}, {"dendritic", &dend_dpo}, {"mixed", &mixed_dpo}}}) {
      const ContextInfoStats& is = res_ptr->model.info_stats;
      s.require(std::string("info bounds (") + label + "): I_emp >= 0, 0 <= I_MM <= I_emp, eta in [0,1], dL_in >= 0",
                is.cond_mi_coarse_raw >= -1e-12 &&
                    is.cond_mi_fine_raw >= -1e-12 &&
                    is.cond_mi_coarse_mm >= -1e-12 &&
                    is.cond_mi_coarse_mm <= is.cond_mi_coarse_raw + 1e-12 &&
                    is.context_uncertainty_reduction >= 0.0 &&
                    is.context_uncertainty_reduction <= 1.0 &&
                    is.in_sample_csg_bit_gain >= -1e-12);
    }

    // Synthetic context-independent grammar: exact I_emp = 0, I_MM = 0, eta = 0!
    const ContextCsgModel m_indep = make_synthetic_csg_model({
        {0u, 0u, 10}, {0u, 1u, 10}, {7u, 0u, 10}, {7u, 1u, 10}
    });
    s.check("synthetic context-independent grammar: H(R|X) == 1.0 bit",
            m_indep.info_stats.cond_entropy_r_given_x - 1.0, 1e-12);
    s.check("synthetic context-independent grammar: exact I_emp(R; C | X) == 0",
            m_indep.info_stats.cond_mi_coarse_raw, 1e-12);
    s.check("synthetic context-independent grammar: exact I_MM(R; C | X) == 0",
            m_indep.info_stats.cond_mi_coarse_mm, 1e-12);
    s.check("synthetic context-independent grammar: exact in-sample CSG bit gain == 0",
            m_indep.info_stats.in_sample_csg_bit_gain, 1e-12);

    // Synthetic context-dependent alternating-district grammar: exact I_emp = 1.0 bit!
    const ContextCsgModel m_dep = make_synthetic_csg_model({
        {0u, 0u, 20}, {7u, 1u, 20}
    });
    const double expected_mm = 1.0 - 1.0 / (2.0 * 40.0 * std::log(2.0));
    s.check("synthetic alternating grammar: exact I_emp(R; C | X) == 1.0 bit",
            m_dep.info_stats.cond_mi_coarse_raw - 1.0, 1e-12);
    s.check("synthetic alternating grammar: exact Miller-Madow I_MM matches analytic formula",
            m_dep.info_stats.cond_mi_coarse_mm - expected_mm, 1e-12);
    s.require("synthetic alternating grammar: eta_ctx > 0.95 and positive in-sample bit gain",
              m_dep.info_stats.context_uncertainty_reduction > 0.95 &&
                  m_dep.info_stats.in_sample_csg_bit_gain > 0.20);

    // Check P_CSG concentrates sharply on context-matched rule while still summing to 1.0.
    const double p_c0_r0 = m_dep.context_rule_prob(0, 0, 0u, false);
    const double p_c0_r1 = m_dep.context_rule_prob(0, 1, 0u, false);
    const double p_c7_r1 = m_dep.context_rule_prob(0, 1, 7u, false);
    const double p_unseen_r0 = m_dep.context_rule_prob(0, 0, 4u, false);
    s.require("synthetic alternating grammar: P_CSG concentrates on context-matched rule and backs off on unseen context",
              p_c0_r0 > 0.90 && p_c7_r1 > 0.90 &&
                  std::fabs((p_c0_r0 + p_c0_r1) - 1.0) < 1e-12 &&
                  std::fabs(p_unseen_r0 - 0.5) < 1e-12);

    // End-to-end graph-induced alternating-district corridor!
    const TypedGraph alt_city_a = make_alternating_context_city(8, 0.0);
    const ContextDpoResult alt_dpo_a = induce_context_dpo(alt_city_a);
    s.require("end-to-end alternating-district city: induces strictly positive I_emp(R; C | X) and bit gain",
              alt_dpo_a.all_gluing_valid &&
                  alt_dpo_a.model.info_stats.cond_mi_coarse_raw > 0.05 &&
                  alt_dpo_a.model.info_stats.cond_mi_coarse_mm > 0.01 &&
                  alt_dpo_a.model.info_stats.in_sample_csg_bit_gain > 0.01);
  }

  // ==========================================================================
  // 5. Causal Derivation DAG, Parallel Independence, Critical Pairs & 18 Features
  // ==========================================================================
  {
    // Standalone Ehrig + Ambient-Context parallel independence checks.
    TypedGraph g_pi{};
    // Distant pair: node 0 -- 1 -- 2 -- 3 -- 4 -- 5 (distance 5 between 0 and 5).
    for (int i = 0; i < 6; ++i) {
      g_pi.add_node(static_cast<double>(i), 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
      if (i > 0) g_pi.add_edge(static_cast<std::size_t>(i - 1), static_cast<std::size_t>(i),
                               EdgeKind::SpatialAdjacency, 1.0);
    }

    DpoRule r_add_lf{};
    r_add_lf.level = 1;
    r_add_lf.boundary_rank = 1;
    r_add_lf.enabled_nac_mask = kNacAll;
    r_add_lf.L.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_add_lf.K = r_add_lf.L;
    r_add_lf.R = r_add_lf.L;
    r_add_lf.l_node_map = {0};
    r_add_lf.r_node_map = {0};
    const std::size_t lf_rv =
        r_add_lf.R.add_node(0.0, 1.0, mk_type(Level1Family::LifelineAndMetabolicInfrastructure));
    r_add_lf.R.add_edge(0, lf_rv, EdgeKind::LifelineService, 1.0);

    DpoRule r_add_sh{};
    r_add_sh.level = 1;
    r_add_sh.boundary_rank = 1;
    r_add_sh.enabled_nac_mask = kNacAll;
    r_add_sh.L.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_add_sh.K = r_add_sh.L;
    r_add_sh.R = r_add_sh.L;
    r_add_sh.l_node_map = {0};
    r_add_sh.r_node_map = {0};
    const std::size_t sh_rv =
        r_add_sh.R.add_node(0.0, 1.0, mk_type(Level1Family::BuiltShelterAndActivity));
    r_add_sh.R.add_edge(0, sh_rv, EdgeKind::StreetConnectivity, 1.0);

    // Distant steps at node 0 and node 5 (5 hops apart) commute cleanly!
    const bool pi_distant = are_dpo_steps_parallel_independent(
        g_pi, r_add_lf, DpoMatch{{0}}, r_add_sh, DpoMatch{{5}});
    s.require("parallel independence (disjoint 5-hop steps): commute cleanly", pi_distant);

    // Adjacent steps at node 0 (adds Lifeline) and node 1 (adds Shelter):
    // Adding Lifeline at node 0 flips node 1's ambient_lifeline_present AND clears NAC_LifelineIsolation!
    const bool pi_coupled = are_dpo_steps_parallel_independent(
        g_pi, r_add_lf, DpoMatch{{0}}, r_add_sh, DpoMatch{{1}});
    s.require("parallel independence (context/NAC-coupled adjacent steps): detected as critical pair",
              !pi_coupled);

    // Deletion conflict: two rules both deleting vertex 2 -> NOT parallel-independent!
    DpoRule r_del{};
    r_del.level = 1;
    r_del.enabled_nac_mask = kNacNone;
    r_del.L.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_del.L.add_node(1.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_del.L.add_node(2.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_del.L.add_edge(0, 1, EdgeKind::SpatialAdjacency, 1.0);
    r_del.L.add_edge(1, 2, EdgeKind::SpatialAdjacency, 1.0);
    r_del.K.add_node(0.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_del.K.add_node(2.0, 0.0, mk_type(Level1Family::BoundaryAndParcelFabric));
    r_del.l_node_map = {0, 2};
    r_del.R = r_del.K;
    r_del.r_node_map = {0, 1};

    const bool pi_del_conflict = are_dpo_steps_parallel_independent(
        g_pi, r_del, DpoMatch{{1, 2, 3}}, r_del, DpoMatch{{1, 2, 3}});
    s.require("parallel independence (Ehrig deletion conflict): rejected cleanly", !pi_del_conflict);

    // Causal Derivation DAG invariants on real woven, dendritic, and mixed cities.
    bool dag_acyclic = true;
    for (const auto& de : woven_dpo.dag.edges) {
      if (de.from_step >= de.to_step) dag_acyclic = false;
    }
    s.require("causal derivation DAG (woven): strictly acyclic topological edge orientation",
              dag_acyclic && woven_dpo.dag.tree_edge_count == woven_dpo.dag.steps.size() - 1);

    s.require("causal derivation DAG (woven): genuine re-entrant & cross-branch context edges",
              woven_dpo.dag.ctx_edge_count > 0 &&
                  woven_dpo.dag.cross_branch_ctx_edge_count > 0 &&
                  woven_dpo.critical_pairs.dag_reentrancy_ratio > 0.20);

    s.require("causal derivation DAG: woven grid has higher re-entrancy ratio than dendritic sprawl",
              woven_dpo.critical_pairs.dag_reentrancy_ratio >
                  dend_dpo.critical_pairs.dag_reentrancy_ratio);

    const CsgDerivationFeatures fv_woven = extract_csg_features(woven_dpo);
    const CsgDerivationFeatures fv_dend = extract_csg_features(dend_dpo);
    const CsgDerivationFeatures fv_mixed = extract_csg_features(mixed_dpo);

    s.require("CsgDerivationFeatures: exactly 18 named features and all finite across archetypes",
              fv_woven.named_features().size() == 18 && fv_woven.all_finite() &&
                  fv_dend.all_finite() && fv_mixed.all_finite());

    s.require("critical-pair metrics in valid [0, 1] probability bounds",
              fv_woven.parallel_independence_rate >= 0.0 &&
                  fv_woven.parallel_independence_rate <= 1.0 &&
                  fv_woven.critical_pair_density >= 0.0 &&
                  fv_woven.critical_pair_density <= 1.0 &&
                  fv_woven.dag_confluence_index >= 0.0 &&
                  fv_woven.dag_confluence_index <= 1.0);

    s.require("DAG box-covering fractal dimension finite, positive, and well-fit (R^2 >= 0.85)",
              fv_woven.dag_box_fractal_dim > 0.5 && fv_woven.dag_fractal_r2 >= 0.85 &&
                  fv_mixed.dag_box_fractal_dim > 0.5 && fv_mixed.dag_fractal_r2 >= 0.85);

    s.require("DAG antichain parallelism >= 1.0 and causal depth ratio >= 1.0",
              fv_woven.dag_antichain_parallelism >= 1.0 &&
                  fv_woven.dag_causal_depth_ratio >= 1.0 &&
                  fv_mixed.dag_antichain_parallelism >= 1.0 &&
                  fv_mixed.dag_causal_depth_ratio >= 1.0);

    // Empirical NAC violation contrast: fragile dendritic sprawl violates NACs far more often
    // than woven resilient mixed-use grid!
    s.require("empirical NAC audit: dendritic sprawl has strictly higher NAC violation rate than woven grid",
              fv_dend.empirical_nac_total_violation_rate >
                  fv_woven.empirical_nac_total_violation_rate &&
                  fv_dend.empirical_nac_cut_violation_rate > 0.0 &&
                  fv_dend.empirical_nac_enclave_violation_rate > 0.0 &&
                  fv_dend.empirical_nac_lifeline_violation_rate > 0.0);

    s.require("empirical NAC audit: woven resilient grid has zero enclave and lifeline-isolation violations",
              fv_woven.empirical_nac_enclave_violation_rate == 0.0 &&
                  fv_woven.empirical_nac_lifeline_violation_rate == 0.0);

    // Mixed city detects genuine critical pairs & context shifts across overlapping steps.
    s.require("critical-pair analyzer: mixed core-enclave city exhibits nonzero critical pairs and overlapping pairs",
              mixed_dpo.critical_pairs.overlapping_pairs > 0 &&
                  mixed_dpo.critical_pairs.critical_pairs > 0 &&
                  fv_mixed.critical_pair_density > 0.0);
  }

  // ==========================================================================
  // 6. Matched-Ladder Prequential Cross-City CFG vs CSG Compression
  // ==========================================================================
  {
    const TypedGraph alt_a = make_alternating_context_city(8, 0.0);
    const TypedGraph alt_b = make_alternating_context_city(10, 100.0);  // distinct held-out city!
    const ContextDpoResult dpo_a = induce_context_dpo(alt_a);
    const ContextDpoResult dpo_b = induce_context_dpo(alt_b);

    // Zero-artifact parity check as alpha_ctx -> infinity (1e12)!
    const PrequentialComparison parity_coarse =
        prequential_csg_vs_cfg(dpo_a.model, dpo_b, 0.5, 1e12, false);
    const PrequentialComparison parity_fine =
        prequential_csg_vs_cfg(dpo_a.model, dpo_b, 0.5, 1e12, true);
    const PrequentialComparison parity_cross =
        prequential_csg_vs_cfg(woven_dpo.model, dend_dpo, 0.5, 1e12, false);

    s.check("matched-ladder prequential parity (coarse, alpha_ctx=1e12): |L_CFG - L_CSG| -> 0",
            parity_coarse.delta_bits_per_node, 1e-8);
    s.check("matched-ladder prequential parity (fine, alpha_ctx=1e12): |L_CFG - L_CSG| -> 0",
            parity_fine.delta_bits_per_node, 1e-8);
    s.check("matched-ladder prequential parity (cross-regime woven->dend, alpha_ctx=1e12): |L_CFG - L_CSG| -> 0",
            parity_cross.delta_bits_per_node, 1e-8);

    // Strictly positive out-of-sample cross-city compression gain on context-coupled city pair!
    const PrequentialComparison gain_ab =
        prequential_csg_vs_cfg(dpo_a.model, dpo_b, 0.5, 1.0, false);
    s.require("prequential cross-city CSG vs CFG (alternating A -> held-out B): strictly positive bit savings",
              gain_ab.cfg_bits_per_node > 0.0 && gain_ab.csg_bits_per_node > 0.0 &&
                  gain_ab.delta_bits_per_node > 0.005 && gain_ab.exact_ctx_hits > 0);

    // Same-regime woven-to-woven compresses strictly better than cross-regime woven-to-dendritic!
    const TypedGraph woven_b = make_woven_grid_city(3, 3);
    const ContextDpoResult woven_b_dpo = induce_context_dpo(woven_b);
    const PrequentialComparison ww = prequential_csg_vs_cfg(woven_dpo.model, woven_b_dpo, 0.5, 2.0, false);
    const PrequentialComparison wd = prequential_csg_vs_cfg(woven_dpo.model, dend_dpo, 0.5, 2.0, false);
    s.require("prequential CSG cross-city specificity: woven->woven codelength < woven->dendritic",
              ww.csg_bits_per_node > 0.0 && ww.csg_bits_per_node < wd.csg_bits_per_node);

    // Empty target city handled safely.
    const ContextDpoResult empty_dpo = induce_context_dpo(TypedGraph{});
    const PrequentialComparison pe = prequential_csg_vs_cfg(dpo_a.model, empty_dpo);
    s.check("prequential CSG vs CFG (empty target): returns exact 0.0", pe.csg_bits_per_node, 1e-12);
  }

  // ==========================================================================
  // 7. Context-Sensitive Procedural City Generator & 4-Way CFG vs CSG Ablation
  // ==========================================================================
  const TypedGraph mixed_cp = make_mixed_core_periphery_city();
  const ContextDpoResult mixed_cp_dpo = induce_context_dpo(mixed_cp);
  {
    ContextProceduralOptions cpo{};
    cpo.seed = 2026ULL;
    cpo.target_nodes = 48;
    cpo.enforce_nacs = true;
    cpo.enable_context_adaptive_tilting = true;
    cpo.purpose = PurposeMode::PreventiveUrbanDesign;

    const ContextProceduralResult cpr = sample_context_dpo_city(mixed_cp_dpo.model, cpo);
    s.require("sample_context_dpo_city: admitted, generates >= 30 nodes, 100% Ehrig gluing verified",
              cpr.firewall.admitted && cpr.graph.node_count() >= 30 &&
                  cpr.rewrites > 0 && cpr.gluing_verified_steps == cpr.rewrites);
    s.require("sample_context_dpo_city: live NAC guards actively refuse fragile candidates",
              cpr.nac_refusal_count > 0 && cpr.nac_refusal_rate > 0.0 &&
                  cpr.nac_enforcement_rate > 0.5);

    // 4-Way Matched-Seed CFG vs CSG Ablation on mixed core-periphery city!
    const FourWayAblationReport ab = run_four_way_cfg_vs_csg_ablation(
        mixed_cp_dpo.hrg.grammar, mixed_cp_dpo.model, 303ULL, 8, 48,
        PurposeMode::PreventiveUrbanDesign);

    s.require("4-way ablation: admitted and all 4 regimes generate valid graphs",
              ab.firewall.admitted &&
                  ab.bridge_ablated.mean_nodes >= 24.0 &&
                  ab.cfg_baseline.mean_nodes >= 24.0 &&
                  ab.cfg_constructive.mean_nodes >= 24.0 &&
                  ab.csg_dpo_nac_constructive.mean_nodes >= 24.0);

    s.require("4-way ablation: CSG+DPO+NAC beats bridge_ablated on targeted Schneider R",
              ab.csg_dpo_nac_constructive.schneider_r_targeted_mean >
                  ab.bridge_ablated.schneider_r_targeted_mean &&
                  ab.delta_r_targ_vs_ablated > 0.05);

    s.require("4-way ablation: CSG+DPO+NAC beats bridge_ablated on percolation p_c (lower is better)",
              ab.csg_dpo_nac_constructive.percolation_pc_mean <
                  ab.bridge_ablated.percolation_pc_mean &&
                  ab.delta_pc_vs_ablated < -0.15);

    s.require("4-way ablation: CSG+DPO+NAC beats bridge_ablated on Buldyrev GMCC survival",
              ab.csg_dpo_nac_constructive.gmcc_survival_mean >
                  ab.bridge_ablated.gmcc_survival_mean &&
                  ab.delta_gmcc_vs_ablated > 0.05);

    s.require("4-way ablation: CSG+DPO+NAC beats bridge_ablated on lifeline reachability",
              ab.csg_dpo_nac_constructive.lifeline_reach_mean >
                  ab.bridge_ablated.lifeline_reach_mean &&
                  ab.delta_lifeline_vs_ablated > 0.50);

    s.require("4-way ablation: CSG+DPO+NAC beats cfg_baseline on targeted Schneider R, p_c, & Forman-Ricci",
              ab.csg_dpo_nac_constructive.schneider_r_targeted_mean >
                  ab.cfg_baseline.schneider_r_targeted_mean &&
                  ab.csg_dpo_nac_constructive.percolation_pc_mean <
                      ab.cfg_baseline.percolation_pc_mean &&
                  ab.csg_dpo_nac_constructive.mean_ricci_mean >
                      ab.cfg_baseline.mean_ricci_mean);

    s.require("4-way ablation: CSG+DPO+NAC beats cfg_baseline on lifeline reachability & enclave isolation",
              ab.csg_dpo_nac_constructive.lifeline_reach_mean >
                  ab.cfg_baseline.lifeline_reach_mean &&
                  ab.csg_dpo_nac_constructive.enclave_isolation_rate_mean <
                      ab.cfg_baseline.enclave_isolation_rate_mean);

    s.require("4-way ablation: CSG+DPO+NAC beats cfg_constructive on lifeline reach, p_c, & enclave isolation",
              ab.csg_dpo_nac_constructive.lifeline_reach_mean >
                  ab.cfg_constructive.lifeline_reach_mean &&
                  ab.csg_dpo_nac_constructive.percolation_pc_mean <
                      ab.cfg_constructive.percolation_pc_mean &&
                  ab.csg_dpo_nac_constructive.enclave_isolation_rate_mean <
                      ab.cfg_constructive.enclave_isolation_rate_mean);

    s.require("4-way ablation: CSG+DPO+NAC enforces live NACs (refusal rate > 0.25)",
              ab.csg_dpo_nac_constructive.nac_refusal_rate_mean > 0.25 &&
                  ab.cfg_baseline.nac_refusal_rate_mean == 0.0 &&
                  ab.cfg_constructive.nac_refusal_rate_mean == 0.0);

    s.require("4-way ablation: CSG+DPO+NAC preserves empirical L1 type fidelity (TV < 0.20)",
              ab.csg_dpo_nac_constructive.l1_tv_distance_mean < 0.20);

    // Woven 4-way check verifying positive Forman-Ricci uplift vs bridge_ablated & tight TV.
    const FourWayAblationReport ab_w = run_four_way_cfg_vs_csg_ablation(
        woven_dpo.hrg.grammar, woven_dpo.model, 404ULL, 6, 48,
        PurposeMode::LifelineRedundancyPlanning);
    s.require("4-way ablation (woven): CSG+DPO+NAC beats bridge_ablated on R_targ, GMCC, Ricci & TV < 0.15",
              ab_w.firewall.admitted &&
                  ab_w.csg_dpo_nac_constructive.schneider_r_targeted_mean >
                      ab_w.bridge_ablated.schneider_r_targeted_mean + 0.15 &&
                  ab_w.csg_dpo_nac_constructive.gmcc_survival_mean >
                      ab_w.bridge_ablated.gmcc_survival_mean + 0.30 &&
                  ab_w.csg_dpo_nac_constructive.mean_ricci_mean >
                      ab_w.bridge_ablated.mean_ricci_mean &&
                  ab_w.csg_dpo_nac_constructive.l1_tv_distance_mean < 0.15);
  }

  // ==========================================================================
  // 8. Bit-Exact Determinism
  // ==========================================================================
  {
    ContextProceduralOptions po{};
    po.seed = 777123456ULL;
    po.target_nodes = 48;
    po.enforce_nacs = true;
    po.purpose = PurposeMode::EquitableCommonsAllocation;

    const ContextProceduralResult g_a = sample_context_dpo_city(mixed_dpo.model, po);
    const ContextProceduralResult g_b = sample_context_dpo_city(mixed_dpo.model, po);
    bool exact_coords = (g_a.graph.node_count() == g_b.graph.node_count());
    for (std::size_t i = 0; exact_coords && i < g_a.graph.node_count(); ++i) {
      if (g_a.graph.nodes[i].x != g_b.graph.nodes[i].x ||
          g_a.graph.nodes[i].y != g_b.graph.nodes[i].y ||
          g_a.graph.nodes[i].type != g_b.graph.nodes[i].type) {
        exact_coords = false;
      }
    }
    s.require("determinism: identical seed produces bit-identical CSG+DPO sampled city",
              g_a.firewall.admitted && g_a.rewrites == g_b.rewrites &&
                  g_a.nac_refusal_count == g_b.nac_refusal_count &&
                  g_a.graph.equals_typed(g_b.graph, 3, true) && exact_coords);

    const CsgDerivationFeatures f1 = extract_csg_features(mixed);
    const CsgDerivationFeatures f2 = extract_csg_features(mixed);
    const auto nf1 = f1.named_features();
    const auto nf2 = f2.named_features();
    double max_diff = 0.0;
    for (std::size_t i = 0; i < nf1.size(); ++i) {
      max_diff = std::max(max_diff, std::fabs(nf1[i].second - nf2[i].second));
    }
    s.check("determinism: identical graph yields bit-identical 18-feature CSG vector",
            max_diff, 0.0);

    const FourWayAblationReport r1 = run_four_way_cfg_vs_csg_ablation(
        mixed_dpo.hrg.grammar, mixed_dpo.model, 99ULL, 3, 36);
    const FourWayAblationReport r2 = run_four_way_cfg_vs_csg_ablation(
        mixed_dpo.hrg.grammar, mixed_dpo.model, 99ULL, 3, 36);
    const double ab_diff =
        std::fabs(r1.csg_dpo_nac_constructive.schneider_r_targeted_mean -
                  r2.csg_dpo_nac_constructive.schneider_r_targeted_mean) +
        std::fabs(r1.csg_dpo_nac_constructive.enclave_isolation_rate_mean -
                  r2.csg_dpo_nac_constructive.enclave_isolation_rate_mean) +
        std::fabs(r1.csg_dpo_nac_constructive.l1_tv_distance_mean -
                  r2.csg_dpo_nac_constructive.l1_tv_distance_mean);
    s.check("determinism: identical seed yields bit-identical 4-way ablation report", ab_diff, 0.0);
  }

  // ==========================================================================
  // 9. Neutrality Declaration Section 3.6 Care-Ethics Firewall (4/4 Admitted, 4/4 Refused)
  // ==========================================================================
  {
    constexpr AdmittedUrbanPurposeGuard<PurposeMode::PreventiveUrbanDesign> g1{};
    constexpr AdmittedUrbanPurposeGuard<PurposeMode::LifelineRedundancyPlanning> g2{};
    constexpr AdmittedUrbanPurposeGuard<PurposeMode::EquitableCommonsAllocation> g3{};
    constexpr AdmittedUrbanPurposeGuard<PurposeMode::DiagnosticResilienceAudit> g4{};
    s.require("firewall (compile-time): all 4 AdmittedUrbanPurposeGuard specializations admitted",
              g1.admitted && g2.admitted && g3.admitted && g4.admitted);

    const std::array<PurposeMode, 4> admitted_modes = {
        PurposeMode::PreventiveUrbanDesign,
        PurposeMode::LifelineRedundancyPlanning,
        PurposeMode::EquitableCommonsAllocation,
        PurposeMode::DiagnosticResilienceAudit};
    const std::array<PurposeMode, 4> refused_modes = {
        PurposeMode::ExclusionaryZoning,
        PurposeMode::SpeculativeDisplacement,
        PurposeMode::InsuranceRedlining,
        PurposeMode::CoerciveClearance};

    constexpr std::string_view kSec36 = "Section 3.6";
    for (PurposeMode m : admitted_modes) {
      const FirewallVerdict v = evaluate_urban_grammar_firewall(m);
      const bool has_cite = std::string_view(v.citation).find(kSec36) != std::string_view::npos;
      ContextProceduralOptions po{};
      po.seed = 42;
      po.target_nodes = 28;
      po.purpose = m;
      const ContextProceduralResult pr = sample_context_dpo_city(mixed_dpo.model, po);
      s.require(std::string("firewall (admitted): ") + v.code,
                v.admitted && has_cite && pr.firewall.admitted && pr.graph.node_count() >= 10);
    }

    for (PurposeMode m : refused_modes) {
      const FirewallVerdict v = evaluate_urban_grammar_firewall(m);
      const bool has_cite = std::string_view(v.citation).find(kSec36) != std::string_view::npos;
      ContextProceduralOptions po{};
      po.seed = 42;
      po.target_nodes = 48;
      po.purpose = m;
      const ContextProceduralResult pr = sample_context_dpo_city(mixed_dpo.model, po);
      s.require(std::string("firewall (refused): ") + v.code,
                !v.admitted && has_cite && !pr.firewall.admitted &&
                    pr.graph.node_count() == 0 && pr.rewrites == 0);
    }

    const FourWayAblationReport ref_ab = run_four_way_cfg_vs_csg_ablation(
        mixed_dpo.hrg.grammar, mixed_dpo.model, 11ULL, 4, 40, PurposeMode::CoerciveClearance);
    s.require("firewall (4-way ablation gate): refuses CoerciveClearance with zero samples",
              !ref_ab.firewall.admitted && ref_ab.csg_dpo_nac_constructive.mean_nodes == 0.0);

    const FourWayAblationReport ref_ab2 = run_four_way_cfg_vs_csg_ablation(
        mixed_dpo.hrg.grammar, mixed_dpo.model, 11ULL, 4, 40, PurposeMode::ExclusionaryZoning);
    s.require("firewall (4-way ablation gate): refuses ExclusionaryZoning with zero samples",
              !ref_ab2.firewall.admitted && ref_ab2.cfg_baseline.mean_nodes == 0.0);
  }

  return s.done();
}
