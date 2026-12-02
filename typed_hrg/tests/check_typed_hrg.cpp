// Comprehensive verification suite for syntaxis::typed_hrg (ADR 0202 Tier 1).
//
// Verifies:
// 1. TypeLattice four-level coarsening (L3 -> L2 -> L1 -> L0), port codes, and
//    Buldyrev two-layer partitioning.
// 2. Exact analytic graph benchmarks: augmented Forman-Ricci curvature,
//    normalized Laplacian Fiedler algebraic connectivity (K_5, C_8, P_6, K_3,3),
//    and Horton-Strahler / Sackin / Colless / box-covering fractal dimension on
//    complete binary and caterpillar derivation trees.
// 3. Exact lossless round-trip derivation replay (replay == original) across
//    woven grid, dendritic sprawl, hub-and-spoke, mixed core-periphery,
//    disconnected, and degenerate graphs at levels 1, 2, and 3.
// 4. Exact Chi-Geman MLE normalization, information-theoretic bounds,
//    branching spectral radius < 1, and prequential cross-city MDL transfer.
// 5. Structural and resilience contrasts: woven heterogeneous grid vs
//    size-matched dendritic cul-de-sac sprawl across all 6 feature families.
// 6. Causal rule ablation, constructive proceduralism, and bit-exact determinism.
// 7. Compile-time and runtime Section 3.6 Care-Ethics Firewall enforcement.

#include <syntaxis/typed_hrg/typed_hrg.hpp>
#include <calx/verification/check.hpp>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

using namespace syntaxis::typed_hrg;

namespace {

// Helper: build a size-matched N = 4 * block_rows * block_cols heterogeneous woven
// urban block-and-avenue city. Each block is a mixed-use K_4 courtyard combining
// Layer A (Mobility + Lifeline) and Layer B (Shelter + Civic/Ecological), woven
// horizontally via triangulated K_4 street bridges and vertically via avenue
// connectors so both Layer A and Layer B are independently 2-connected with
// positive augmented Forman-Ricci curvature.
TypedGraph make_woven_grid_city(std::size_t block_rows, std::size_t block_cols) {
  TypedGraph g{};
  auto blk_id = [block_cols](std::size_t r, std::size_t c, std::size_t slot) {
    return (r * block_cols + c) * 4 + slot;
  };

  for (std::size_t r = 0; r < block_rows; ++r) {
    for (std::size_t c = 0; c < block_cols; ++c) {
      const double ox = static_cast<double>(c) * 3.0;
      const double oy = static_cast<double>(r) * 3.0;
      // Slot 0: Mobility (Layer A, West-North)
      g.add_node(ox, oy,
                 NodeType{static_cast<std::uint8_t>(Level1Family::MobilityAndInterface),
                          static_cast<std::uint16_t>(10 + (c % 3)),
                          static_cast<std::uint16_t>(100 + ((r + c) % 4))},
                 NodeAttributes{0.70, 0.90, 2});
      // Slot 1: Lifeline or Mobility (Layer A, East-North)
      const bool is_life = ((r + c) % 2 == 0);
      g.add_node(ox + 1.0, oy,
                 is_life
                     ? NodeType{static_cast<std::uint8_t>(Level1Family::LifelineAndMetabolicInfrastructure),
                                static_cast<std::uint16_t>(20 + (r % 3)),
                                static_cast<std::uint16_t>(200 + ((r + c) % 5))}
                     : NodeType{static_cast<std::uint8_t>(Level1Family::MobilityAndInterface),
                                static_cast<std::uint16_t>(11 + (r % 2)),
                                static_cast<std::uint16_t>(110 + (c % 3))},
                 is_life ? NodeAttributes{0.95, 0.45, 3} : NodeAttributes{0.75, 0.85, 2});
      // Slot 2: Built Shelter (Layer B, West-South)
      g.add_node(ox, oy + 1.0,
                 NodeType{static_cast<std::uint8_t>(Level1Family::BuiltShelterAndActivity),
                          static_cast<std::uint16_t>(1 + (c % 4)),
                          static_cast<std::uint16_t>(10 + ((r * 3 + c) % 6))},
                 NodeAttributes{0.25, 0.30, 1});
      // Slot 3: Civic Commons or Ecological Blue-Green Commons (Layer B, East-South)
      const bool is_civic = ((r + c) % 2 == 0);
      g.add_node(ox + 1.0, oy + 1.0,
                 is_civic
                     ? NodeType{static_cast<std::uint8_t>(Level1Family::SocialAndCivicCommons),
                                static_cast<std::uint16_t>(40 + (c % 2)),
                                static_cast<std::uint16_t>(400 + (r % 4))}
                     : NodeType{static_cast<std::uint8_t>(Level1Family::EcologicalAndBlueGreenCommons),
                                static_cast<std::uint16_t>(30 + (r % 2)),
                                static_cast<std::uint16_t>(300 + (c % 3))},
                 is_civic ? NodeAttributes{0.85, 1.00, 3} : NodeAttributes{0.45, 1.00, 2});
    }
  }

  for (std::size_t r = 0; r < block_rows; ++r) {
    for (std::size_t c = 0; c < block_cols; ++c) {
      const std::size_t a0 = blk_id(r, c, 0);
      const std::size_t a1 = blk_id(r, c, 1);
      const std::size_t b2 = blk_id(r, c, 2);
      const std::size_t b3 = blk_id(r, c, 3);
      // Intra-block K_4 mixed-use courtyard (6 edges, every edge in 2+ triangles).
      g.add_edge(a0, a1, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(b2, b3, EdgeKind::SpatialAdjacency, 1.0);
      g.add_edge(a0, b2, EdgeKind::StreetConnectivity, 1.0);
      g.add_edge(a1, b3, EdgeKind::LifelineService, 1.0);
      g.add_edge(a0, b3, EdgeKind::CivicInterface, 1.414);
      g.add_edge(a1, b2, EdgeKind::LifelineService, 1.414);

      // Horizontal K_4 woven bridge linking {a1, b3} to {a0', b2'} of (r, c+1).
      if (c + 1 < block_cols) {
        const std::size_t na0 = blk_id(r, c + 1, 0);
        const std::size_t nb2 = blk_id(r, c + 1, 2);
        g.add_edge(a1, na0, EdgeKind::StreetConnectivity, 1.0);
        g.add_edge(b3, nb2, EdgeKind::BlueGreenBuffer, 1.0);
        g.add_edge(a1, nb2, EdgeKind::LifelineService, 1.414);
        g.add_edge(b3, na0, EdgeKind::CivicInterface, 1.414);
      }

      // Vertical K_4 avenue bridges: on boundary avenues (c == 0 uses free West face {a0, b2};
      // c == block_cols-1 uses free East face {a1, b3}) and staggered interior avenues
      // ((r + c) % 2 == 0 uses {a0, b2}). Each 4-edge K_4 bridge connects Layer A vertically,
      // Layer B vertically, and closes cross-family triangles with positive Forman-Ricci curvature.
      if (r + 1 < block_rows) {
        if (c == 0 || (c < block_cols - 1 && (r + c) % 2 == 0)) {
          const std::size_t sa0 = blk_id(r + 1, c, 0);
          const std::size_t sb2 = blk_id(r + 1, c, 2);
          g.add_edge(a0, sa0, EdgeKind::TransitLink, 1.0);
          g.add_edge(b2, sb2, EdgeKind::BlueGreenBuffer, 1.0);
          g.add_edge(a0, sb2, EdgeKind::CivicInterface, 1.414);
          g.add_edge(b2, sa0, EdgeKind::LifelineService, 1.414);
        }
        if (c + 1 == block_cols) {
          const std::size_t sa1 = blk_id(r + 1, c, 1);
          const std::size_t sb3 = blk_id(r + 1, c, 3);
          g.add_edge(a1, sa1, EdgeKind::LifelineService, 1.0);
          g.add_edge(b3, sb3, EdgeKind::CivicInterface, 1.0);
          g.add_edge(a1, sb3, EdgeKind::LifelineService, 1.414);
          g.add_edge(b3, sa1, EdgeKind::CivicInterface, 1.414);
        }
      }
    }
  }
  return g;
}

// Helper: build a size-matched N-node dendritic cul-de-sac sprawl tree.
// Layer A forms a branching arterial tree; mono-functional Layer B residential pods
// attach via single cut-edges with zero triangles and low cross-family mixing.
TypedGraph make_dendritic_sprawl_city(std::size_t n_nodes) {
  TypedGraph g{};
  if (n_nodes == 0) return g;

  // Build a balanced binary tree topology of exactly n_nodes vertices (0 cycles, every edge a bridge).
  for (std::size_t i = 0; i < n_nodes; ++i) {
    // Compute depth and horizontal spread for deterministic spatial layout.
    std::size_t depth = 0;
    std::size_t tmp = i + 1;
    while (tmp > 1) {
      tmp >>= 1;
      ++depth;
    }
    const std::size_t level_start = (static_cast<std::size_t>(1) << depth) - 1;
    const std::size_t pos_in_level = i - level_start;
    const double span = static_cast<double>(static_cast<std::size_t>(1) << depth);
    const double x = (static_cast<double>(pos_in_level) + 0.5) / span * 16.0;
    const double y = static_cast<double>(depth) * 2.0;

    // Upper arterial trunk is Layer A (Mobility + 1 root Lifeline); lower cul-de-sac pods are Layer B (mostly Shelter).
    NodeType nt{};
    NodeAttributes attr{};
    if (i == 0) {
      nt = NodeType{static_cast<std::uint8_t>(Level1Family::LifelineAndMetabolicInfrastructure), 20, 200};
      attr = NodeAttributes{1.0, 0.3, 3};
    } else if (i < n_nodes / 3) {
      nt = NodeType{static_cast<std::uint8_t>(Level1Family::MobilityAndInterface),
                    static_cast<std::uint16_t>(10 + (i % 2)), 100};
      attr = NodeAttributes{0.6, 0.7, 2};
    } else if (i == n_nodes / 3) {
      nt = NodeType{static_cast<std::uint8_t>(Level1Family::SocialAndCivicCommons), 40, 400};
      attr = NodeAttributes{0.7, 0.8, 2};
    } else {
      nt = NodeType{static_cast<std::uint8_t>(Level1Family::BuiltShelterAndActivity),
                    static_cast<std::uint16_t>(1 + (i % 2)),
                    static_cast<std::uint16_t>(10 + (i % 2))};
      attr = NodeAttributes{0.1, 0.2, 1};
    }
    g.add_node(x, y, nt, attr);
  }

  for (std::size_t i = 1; i < n_nodes; ++i) {
    const std::size_t p = (i - 1) / 2;
    const bool same_l1 = (g.nodes[p].type.l1 == g.nodes[i].type.l1);
    const EdgeKind ek = same_l1
                            ? (g.nodes[i].type.l1 == 1 ? EdgeKind::StreetConnectivity
                                                       : EdgeKind::SpatialAdjacency)
                            : EdgeKind::LifelineService;
    g.add_edge(p, i, ek, 1.0);
  }
  return g;
}

// Helper: hub-and-spoke lifeline city (central redundant ring + radial spokes to districts).
TypedGraph make_hub_and_spoke_city(std::size_t n_nodes) {
  TypedGraph g{};
  const std::size_t ring = std::min<std::size_t>(8, n_nodes);
  for (std::size_t i = 0; i < ring; ++i) {
    const double ang = 6.283185307179586 * static_cast<double>(i) / static_cast<double>(ring);
    const std::uint8_t l1 = (i % 2 == 0)
                                ? static_cast<std::uint8_t>(Level1Family::LifelineAndMetabolicInfrastructure)
                                : static_cast<std::uint8_t>(Level1Family::SocialAndCivicCommons);
    g.add_node(2.0 * std::cos(ang), 2.0 * std::sin(ang),
               NodeType{l1, static_cast<std::uint16_t>(l1 * 10 + 1), static_cast<std::uint16_t>(l1 * 100 + i)},
               NodeAttributes{0.9, 0.8, 3});
  }
  for (std::size_t i = 0; i < ring; ++i) {
    g.add_edge(i, (i + 1) % ring, EdgeKind::TransitLink, 1.0);
    if (ring >= 4) g.add_edge(i, (i + 2) % ring, EdgeKind::LifelineService, 1.3);
  }
  for (std::size_t i = ring; i < n_nodes; ++i) {
    const std::size_t spoke = (i - ring) % ring;
    const std::size_t step = (i - ring) / ring + 1;
    const double ang = 6.283185307179586 * static_cast<double>(spoke) / static_cast<double>(ring);
    const std::uint8_t l1 = (step % 2 == 1)
                                ? static_cast<std::uint8_t>(Level1Family::MobilityAndInterface)
                                : static_cast<std::uint8_t>(Level1Family::BuiltShelterAndActivity);
    g.add_node((2.0 + 1.5 * static_cast<double>(step)) * std::cos(ang),
               (2.0 + 1.5 * static_cast<double>(step)) * std::sin(ang),
               NodeType{l1, static_cast<std::uint16_t>(l1 * 10 + (step % 3)),
                        static_cast<std::uint16_t>(l1 * 100 + (i % 5))},
               NodeAttributes{0.4, 0.6, 1});
    const std::size_t parent = (step == 1) ? spoke : (i - ring);
    g.add_edge(parent, i, EdgeKind::StreetConnectivity, 1.0);
  }
  return g;
}

// Helper: mixed core-periphery city combining a 3x3 woven block core (36 nodes) with
// 36 peripheral dendritic cul-de-sac nodes so the induced grammar contains BOTH
// woven positive-Ricci / lifeline-redundant rules AND dendritic rank-1 cut rules.
TypedGraph make_mixed_core_periphery_city() {
  TypedGraph g = make_woven_grid_city(3, 3);
  const std::size_t core_n = g.node_count();
  // Attach 6 branching cul-de-sac corridors of 6 nodes each to core boundary nodes.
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
          NodeType{static_cast<std::uint8_t>(Level1Family::MobilityAndInterface), 11, 110},
          NodeAttributes{0.5, 0.7, 1});
      g.add_edge(prev, mob, EdgeKind::StreetConnectivity, 1.0);
      const std::size_t sh = g.add_node(
          bx + dx * static_cast<double>(s + 1) + 0.5,
          by + dy * static_cast<double>(s + 1) - 0.5,
          NodeType{static_cast<std::uint8_t>(Level1Family::BuiltShelterAndActivity), 2, 20},
          NodeAttributes{0.1, 0.2, 1});
      g.add_edge(mob, sh, EdgeKind::SpatialAdjacency, 1.0);
      prev = mob;
    }
  }
  (void)core_n;
  return g;
}

// Helper: complete graph K_n, cycle C_n, path P_n, complete bipartite K_{a,b}.
TypedGraph make_complete_graph(std::size_t n) {
  TypedGraph g{};
  for (std::size_t i = 0; i < n; ++i) {
    g.add_node(static_cast<double>(i), 0.0, NodeType{1, 10, 100});
  }
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = i + 1; j < n; ++j) g.add_edge(i, j);
  }
  return g;
}

TypedGraph make_cycle_graph(std::size_t n) {
  TypedGraph g{};
  for (std::size_t i = 0; i < n; ++i) {
    const double a = 6.283185307179586 * static_cast<double>(i) / static_cast<double>(n);
    g.add_node(std::cos(a), std::sin(a), NodeType{1, 10, 100});
  }
  for (std::size_t i = 0; i < n; ++i) g.add_edge(i, (i + 1) % n);
  return g;
}

TypedGraph make_path_graph(std::size_t n) {
  TypedGraph g{};
  for (std::size_t i = 0; i < n; ++i) g.add_node(static_cast<double>(i), 0.0, NodeType{1, 10, 100});
  for (std::size_t i = 0; i + 1 < n; ++i) g.add_edge(i, i + 1);
  return g;
}

TypedGraph make_complete_bipartite(std::size_t a, std::size_t b) {
  TypedGraph g{};
  for (std::size_t i = 0; i < a; ++i) g.add_node(static_cast<double>(i), 0.0, NodeType{1, 10, 100});
  for (std::size_t j = 0; j < b; ++j) g.add_node(static_cast<double>(j), 1.0, NodeType{0, 1, 10});
  for (std::size_t i = 0; i < a; ++i) {
    for (std::size_t j = 0; j < b; ++j) g.add_edge(i, a + j);
  }
  return g;
}

// Helper: construct an exact complete binary DerivationTree of depth `h` (2^(h+1) - 1 nodes).
DerivationTree make_complete_binary_tree(std::size_t h) {
  DerivationTree t{};
  const std::size_t total = (static_cast<std::size_t>(1) << (h + 1)) - 1;
  t.root_step = 0;
  t.steps.resize(total);
  for (std::size_t i = 0; i < total; ++i) {
    DerivationStep st{};
    st.step_id = i;
    st.parent_step = (i == 0) ? kNoStep : (i - 1) / 2;
    std::size_t d = 0;
    std::size_t x = i + 1;
    while (x > 1) {
      x >>= 1;
      ++d;
    }
    st.depth = d;
    if (2 * i + 2 < total) {
      st.child_steps = {2 * i + 1, 2 * i + 2};
    }
    t.steps[i] = std::move(st);
  }
  return t;
}

// Helper: construct an exact caterpillar binary DerivationTree with `L` leaves.
DerivationTree make_caterpillar_tree(std::size_t n_leaves) {
  DerivationTree t{};
  t.root_step = 0;
  std::size_t cur = 0;
  t.steps.push_back(DerivationStep{0, kNoStep, 0, 0, 0, {}, {}, {}});
  for (std::size_t i = 1; i < n_leaves; ++i) {
    const std::size_t left_leaf = t.steps.size();
    t.steps.push_back(DerivationStep{left_leaf, cur, i, 0, 0, {}, {}, {}});
    const std::size_t right_node = t.steps.size();
    t.steps.push_back(DerivationStep{right_node, cur, i, 0, 0, {}, {}, {}});
    t.steps[cur].child_steps = {left_leaf, right_node};
    cur = right_node;
  }
  return t;
}

double max_chi_geman_error(const TypedHRG& gr) {
  double worst = 0.0;
  for (std::size_t nid = 0; nid < gr.rules_by_nt.size(); ++nid) {
    const auto& rids = gr.rules_by_nt[nid];
    if (rids.empty()) continue;
    double psum = 0.0;
    std::size_t csum = 0;
    for (std::uint32_t rid : rids) {
      psum += gr.rules[rid].probability;
      csum += gr.rules[rid].count;
    }
    worst = std::max(worst, std::fabs(psum - 1.0));
    if (csum > 0) {
      for (std::uint32_t rid : rids) {
        const double expected =
            static_cast<double>(gr.rules[rid].count) / static_cast<double>(csum);
        worst = std::max(worst, std::fabs(gr.rules[rid].probability - expected));
      }
    }
  }
  return worst;
}

}  // namespace

int main() {
  calx::verification::Suite s;

  // ==========================================================================
  // 1. TypeLattice & Four-Level Taxonomy Coarsening
  // ==========================================================================
  {
    const NodeType t{2, 24, 247};
    const NodeType p3 = t.project_to_level(3);
    const NodeType p2 = t.project_to_level(2);
    const NodeType p1 = t.project_to_level(1);
    const NodeType p0 = t.project_to_level(0);

    s.require("taxonomy: level 3 preserves full (l1, l2, l3)", p3 == t);
    s.require("taxonomy: level 2 clears l3 and keeps (l1, l2)",
              p2 == NodeType{2, 24, 0});
    s.require("taxonomy: level 1 clears (l2, l3) and keeps l1",
              p1 == NodeType{2, 0, 0});
    s.require("taxonomy: level 0 collapses to root (0, 0, 0)",
              p0 == NodeType{0, 0, 0});
    s.require("taxonomy: functorial coarsening L3 -> L2 -> L1 == L3 -> L1",
              p3.project_to_level(2).project_to_level(1) == p1);
    s.require("taxonomy: idempotency of coarsening at all levels",
              p2.project_to_level(2) == p2 && p1.project_to_level(1) == p1);
    s.require("taxonomy: TypeLattice::refines consistency",
              TypeLattice::refines(t, p2, 2) &&
                  TypeLattice::refines(t, p1, 1) &&
                  !TypeLattice::refines(NodeType{3, 24, 247}, p1, 1));
    s.require("taxonomy: port_code separates distinct L1 families at L1 and L2",
              NodeType{0, 10, 1}.port_code(1) != NodeType{1, 10, 1}.port_code(1) &&
                  NodeType{0, 10, 1}.port_code(2) != NodeType{1, 10, 1}.port_code(2));
    s.require("taxonomy: Buldyrev Layer A = Mobility + Lifeline",
              TypeLattice::is_layer_a(NodeType{1, 0, 0}) &&
                  TypeLattice::is_layer_a(NodeType{2, 0, 0}) &&
                  !TypeLattice::is_layer_a(NodeType{0, 0, 0}));
    s.require("taxonomy: Buldyrev Layer B = Shelter + Ecological + Civic",
              TypeLattice::is_layer_b(NodeType{0, 0, 0}) &&
                  TypeLattice::is_layer_b(NodeType{3, 0, 0}) &&
                  TypeLattice::is_layer_b(NodeType{4, 0, 0}) &&
                  !TypeLattice::is_layer_b(NodeType{1, 0, 0}) &&
                  !TypeLattice::is_layer_b(NodeType{5, 0, 0}));

    // Simple graph guards and syntaxis::graphs bridge.
    TypedGraph sg{};
    const std::size_t a = sg.add_node(0.0, 0.0, NodeType{0, 1, 1});
    const std::size_t b = sg.add_node(1.0, 0.0, NodeType{1, 1, 1});
    const bool e1 = sg.add_edge(a, b, EdgeKind::StreetConnectivity, 1.0);
    const bool e_dup = sg.add_edge(b, a, EdgeKind::StreetConnectivity, 1.0);
    const bool e_self = sg.add_edge(a, a, EdgeKind::StreetConnectivity, 1.0);
    const auto geom_g = sg.to_geometric_graph();
    s.require("TypedGraph: rejects self-loops and duplicate edges",
              e1 && !e_dup && !e_self && sg.edge_count() == 1);
    s.require("TypedGraph: to_geometric_graph preserves vertices and edges",
              geom_g.size() == 2 && geom_g.edge_count() == 1 && geom_g.joined(0, 1));
  }

  // ==========================================================================
  // 2. Exact Analytic Graph, Spectral & Syntax-Tree Benchmarks
  // ==========================================================================
  {
    const TypedGraph k3 = make_complete_graph(3);
    const TypedGraph k4 = make_complete_graph(4);
    const TypedGraph k5 = make_complete_graph(5);
    const TypedGraph c4 = make_cycle_graph(4);
    const TypedGraph c8 = make_cycle_graph(8);
    const TypedGraph p6 = make_path_graph(6);
    const TypedGraph k33 = make_complete_bipartite(3, 3);

    s.check("Forman-Ricci: K_3 exact edge curvature (+3.0)",
            std::fabs(edge_forman_ricci(k3, 0) - 3.0), 1e-12);
    s.check("Forman-Ricci: K_4 exact edge curvature (+4.0)",
            std::fabs(edge_forman_ricci(k4, 0) - 4.0), 1e-12);
    s.check("Forman-Ricci: C_4 exact edge curvature (0.0)",
            std::fabs(edge_forman_ricci(c4, 0) - 0.0), 1e-12);

    // Tree edge between two degree-3 hubs: 4 - 3 - 3 + 0 = -2.0.
    TypedGraph double_star{};
    for (int i = 0; i < 6; ++i) double_star.add_node(static_cast<double>(i), 0.0, NodeType{1, 1, 1});
    double_star.add_edge(0, 1);  // edge 0: central bridge between deg-3 nodes 0 and 1
    double_star.add_edge(0, 2);
    double_star.add_edge(0, 3);
    double_star.add_edge(1, 4);
    double_star.add_edge(1, 5);
    s.check("Forman-Ricci: degree-3 tree bridge exact curvature (-2.0)",
            std::fabs(edge_forman_ricci(double_star, 0) - (-2.0)), 1e-12);

    // Exact normalized Laplacian Fiedler eigenvalues lambda_2.
    s.check("Fiedler lambda_2: K_5 exact (5/4 = 1.25)",
            std::fabs(algebraic_connectivity_l2(k5) - 1.25), 1e-10);
    s.check("Fiedler lambda_2: C_8 exact (1 - cos(pi/4))",
            std::fabs(algebraic_connectivity_l2(c8) - (1.0 - std::cos(3.14159265358979323846 / 4.0))),
            1e-10);
    s.check("Fiedler lambda_2: P_6 exact (1 - cos(pi/5))",
            std::fabs(algebraic_connectivity_l2(p6) - (1.0 - std::cos(3.14159265358979323846 / 5.0))),
            1e-10);
    s.check("Fiedler lambda_2: K_{3,3} exact (1.0)",
            std::fabs(algebraic_connectivity_l2(k33) - 1.0), 1e-10);

    // Lanczos path for larger cycle C_60 (n > 40 exercises Lanczos Krylov solver).
    const TypedGraph c60 = make_cycle_graph(60);
    const double c60_exact = 1.0 - std::cos(2.0 * 3.14159265358979323846 / 60.0);
    s.check("Fiedler lambda_2 (Lanczos n=60): C_60 exact (1 - cos(2*pi/60))",
            std::fabs(algebraic_connectivity_l2(c60) - c60_exact), 1e-7);

    // Complete binary derivation tree (depth 4, 31 nodes) vs caterpillar tree (16 leaves).
    const DerivationTree cbt = make_complete_binary_tree(4);
    const auto cbt_geom = detail::analyze_derivation_tree_geometry(cbt);
    s.check("tree geometry: complete binary tree Horton-Strahler R_B == 2.0",
            std::fabs(cbt_geom.horton_strahler_ratio - 2.0), 1e-12);
    s.check("tree geometry: complete binary tree normalized Sackin == 0.0",
            std::fabs(cbt_geom.sackin_imbalance_norm), 1e-12);
    s.check("tree geometry: complete binary tree normalized Colless == 0.0",
            std::fabs(cbt_geom.colless_imbalance_norm), 1e-12);
    s.require("tree geometry: complete binary tree box-covering fractal dim > 0",
              cbt_geom.fractal_dim > 0.5 && cbt_geom.fractal_r2 > 0.7,
              "d_B=" + std::to_string(cbt_geom.fractal_dim) +
                  ", R2=" + std::to_string(cbt_geom.fractal_r2));

    const DerivationTree cat = make_caterpillar_tree(16);
    const auto cat_geom = detail::analyze_derivation_tree_geometry(cat);
    s.require("tree geometry: caterpillar tree Horton-Strahler R_B > 2.0",
              cat_geom.horton_strahler_ratio > 2.0,
              "R_B=" + std::to_string(cat_geom.horton_strahler_ratio));
    s.check("tree geometry: caterpillar tree normalized Sackin == 1.0",
            std::fabs(cat_geom.sackin_imbalance_norm - 1.0), 1e-12);
    s.check("tree geometry: caterpillar tree normalized Colless == 1.0",
            std::fabs(cat_geom.colless_imbalance_norm - 1.0), 1e-12);
  }

  // ==========================================================================
  // 3. Exact Lossless Round-Trip Derivation Replay (All Archetypes & Levels)
  // ==========================================================================
  const TypedGraph woven = make_woven_grid_city(4, 4);        // 64 nodes
  const TypedGraph dendritic = make_dendritic_sprawl_city(64);// 64 nodes
  const TypedGraph hub_spoke = make_hub_and_spoke_city(64);   // 64 nodes
  const TypedGraph mixed = make_mixed_core_periphery_city();  // 72 nodes

  const TypedHRGResult woven_l1 = induce_typed_hrg(woven, InductionOptions{1, 5, false});
  const TypedHRGResult woven_l2 = induce_typed_hrg(woven, InductionOptions{2, 5, false});
  const TypedHRGResult woven_l3 = induce_typed_hrg(woven, InductionOptions{3, 5, false});

  const TypedHRGResult dend_l1 = induce_typed_hrg(dendritic, InductionOptions{1, 5, false});
  const TypedHRGResult dend_l2 = induce_typed_hrg(dendritic, InductionOptions{2, 5, false});
  const TypedHRGResult dend_l3 = induce_typed_hrg(dendritic, InductionOptions{3, 5, false});

  const TypedHRGResult hub_l1 = induce_typed_hrg(hub_spoke, InductionOptions{1, 5, false});
  const TypedHRGResult hub_l3 = induce_typed_hrg(hub_spoke, InductionOptions{3, 5, false});

  const TypedHRGResult mixed_l1 = induce_typed_hrg(mixed, InductionOptions{1, 5, false});
  const TypedHRGResult mixed_l3 = induce_typed_hrg(mixed, InductionOptions{3, 5, false});

  s.require("lossless replay: woven city at Level 1 == original",
            replay_derivation(woven_l1).equals_typed(woven, 1));
  s.require("lossless replay: woven city at Level 2 == original",
            replay_derivation(woven_l2).equals_typed(woven, 2));
  s.require("lossless replay: woven city at Level 3 == original (full L1,L2,L3)",
            replay_derivation(woven_l3).equals_typed(woven, 3));
  s.require("lossless replay: dendritic city at Level 1 == original",
            replay_derivation(dend_l1).equals_typed(dendritic, 1));
  s.require("lossless replay: dendritic city at Level 2 == original",
            replay_derivation(dend_l2).equals_typed(dendritic, 2));
  s.require("lossless replay: dendritic city at Level 3 == original",
            replay_derivation(dend_l3).equals_typed(dendritic, 3));
  s.require("lossless replay: hub-and-spoke city at Level 1 == original",
            replay_derivation(hub_l1).equals_typed(hub_spoke, 1));
  s.require("lossless replay: hub-and-spoke city at Level 3 == original",
            replay_derivation(hub_l3).equals_typed(hub_spoke, 3));
  s.require("lossless replay: mixed core-periphery city at Level 1 == original",
            replay_derivation(mixed_l1).equals_typed(mixed, 1));
  s.require("lossless replay: mixed core-periphery city at Level 3 == original",
            replay_derivation(mixed_l3).equals_typed(mixed, 3));

  // Verify pure-derivation replay (without exact coordinate overrides) also matches exact node/edge counts!
  {
    const ReplayResult pure_rep = replay_derivation_with_bijection(woven_l3, false);
    s.require("pure HRG replay (no coord hint): exact node & edge count on woven L3",
              pure_rep.graph.node_count() == woven.node_count() &&
                  pure_rep.graph.edge_count() == woven.edge_count(),
              std::to_string(pure_rep.graph.node_count()) + " nodes, " +
                  std::to_string(pure_rep.graph.edge_count()) + " edges");
  }

  // Disconnected two-island city + 1-node + empty graph edge cases.
  {
    TypedGraph two_islands{};
    for (int island = 0; island < 2; ++island) {
      const std::size_t base = two_islands.node_count();
      const double ox = static_cast<double>(island) * 20.0;
      for (int i = 0; i < 8; ++i) {
        two_islands.add_node(ox + static_cast<double>(i % 4), static_cast<double>(i / 4),
                             NodeType{static_cast<std::uint8_t>(i % 5), static_cast<std::uint16_t>(i),
                                      static_cast<std::uint16_t>(i + 10)});
      }
      for (int i = 0; i < 8; ++i) {
        if (i % 4 < 3) two_islands.add_edge(base + static_cast<std::size_t>(i),
                                            base + static_cast<std::size_t>(i + 1));
        if (i < 4) two_islands.add_edge(base + static_cast<std::size_t>(i),
                                        base + static_cast<std::size_t>(i + 4));
      }
    }
    const TypedHRGResult isl_res = induce_typed_hrg(two_islands, InductionOptions{3, 4, false});
    s.require("lossless replay: disconnected two-island graph == original",
              replay_derivation(isl_res).equals_typed(two_islands, 3));

    TypedGraph single{};
    single.add_node(1.0, 2.0, NodeType{0, 1, 2});
    const TypedHRGResult single_res = induce_typed_hrg(single, InductionOptions{3, 4, false});
    s.require("lossless replay: single-node graph == original",
              replay_derivation(single_res).equals_typed(single, 3));

    TypedGraph empty_g{};
    const auto empty_fv = extract_derivation_features(empty_g);
    const auto single_fv = extract_derivation_features(single);
    s.require("degenerate graphs: empty & single-node feature vectors strictly finite",
              empty_fv.all_finite() && single_fv.all_finite());
  }

  // ==========================================================================
  // 4. Chi-Geman MLE Normalization, Entropy Bounds & Prequential Transfer
  // ==========================================================================
  s.check("Chi-Geman MLE: woven L1 probabilities sum to 1 and equal count/total",
          max_chi_geman_error(woven_l1.grammar), 1e-12);
  s.check("Chi-Geman MLE: woven L3 probabilities sum to 1 and equal count/total",
          max_chi_geman_error(woven_l3.grammar), 1e-12);
  s.check("Chi-Geman MLE: dendritic L1 probabilities sum to 1 and equal count/total",
          max_chi_geman_error(dend_l1.grammar), 1e-12);
  s.check("Chi-Geman MLE: hub-and-spoke L1 probabilities sum to 1 and equal count/total",
          max_chi_geman_error(hub_l1.grammar), 1e-12);
  s.check("Chi-Geman MLE: mixed L1 probabilities sum to 1 and equal count/total",
          max_chi_geman_error(mixed_l1.grammar), 1e-12);

  // Cross-resolution monotonicity: finer taxonomy level >= coarser nonterminal count.
  s.require("cross-resolution: nonterminal count non-decreasing L1 <= L2 <= L3 on woven",
            woven_l1.grammar.nonterminals.size() <= woven_l2.grammar.nonterminals.size() &&
                woven_l2.grammar.nonterminals.size() <= woven_l3.grammar.nonterminals.size(),
            "L1=" + std::to_string(woven_l1.grammar.nonterminals.size()) +
                ", L2=" + std::to_string(woven_l2.grammar.nonterminals.size()) +
                ", L3=" + std::to_string(woven_l3.grammar.nonterminals.size()));

  // Prequential cross-city MDL transfer.
  {
    const double cl_w_w = prequential_codelength(woven_l1.grammar, woven_l1, 0.5);
    const double cl_w_d = prequential_codelength(woven_l1.grammar, dend_l1, 0.5);
    const double cl_d_d = prequential_codelength(dend_l1.grammar, dend_l1, 0.5);
    const double cl_d_w = prequential_codelength(dend_l1.grammar, woven_l1, 0.5);

    const TypedGraph woven_small = make_woven_grid_city(3, 3);
    const TypedHRGResult woven_s_l1 = induce_typed_hrg(woven_small, InductionOptions{1, 5, false});
    const double cl_w_ws = prequential_codelength(woven_l1.grammar, woven_s_l1, 0.5);

    s.require("prequential MDL: all codelengths strictly positive and finite",
              std::isfinite(cl_w_w) && cl_w_w > 0.0 &&
                  std::isfinite(cl_w_d) && cl_w_d > 0.0 &&
                  std::isfinite(cl_d_d) && cl_d_d > 0.0 &&
                  std::isfinite(cl_d_w) && cl_d_w > 0.0 &&
                  std::isfinite(cl_w_ws) && cl_w_ws > 0.0);
    s.require("prequential MDL: self_codelength(woven) < cross_family(woven -> dendritic)",
              cl_w_w < cl_w_d,
              "self=" + std::to_string(cl_w_w) + ", cross=" + std::to_string(cl_w_d));
    s.require("prequential MDL: self_codelength(dendritic) < cross_family(dendritic -> woven)",
              cl_d_d < cl_d_w,
              "self=" + std::to_string(cl_d_d) + ", cross=" + std::to_string(cl_d_w));
    s.require("prequential MDL: self_codelength(woven) <= out-of-sample woven_small",
              cl_w_w <= cl_w_ws + 1e-9,
              "self=" + std::to_string(cl_w_w) + ", small=" + std::to_string(cl_w_ws));
  }

  // ==========================================================================
  // 5. Six-Family Feature Extraction & Woven vs Dendritic Contrast Checks
  // ==========================================================================
  FeatureOptions fopt{};
  fopt.seed = 20261202ULL;
  fopt.mc_trials = 20;
  fopt.compute_null_kl = true;

  const DerivationFeatureVector fv_woven = extract_derivation_features(woven, woven_l1, fopt);
  const DerivationFeatureVector fv_dend = extract_derivation_features(dendritic, dend_l1, fopt);
  const DerivationFeatureVector fv_hub = extract_derivation_features(hub_spoke, hub_l1, fopt);
  const DerivationFeatureVector fv_mixed = extract_derivation_features(mixed, mixed_l1, fopt);

  s.require("features: all 32 named features strictly finite on woven city", fv_woven.all_finite());
  s.require("features: all 32 named features strictly finite on dendritic city", fv_dend.all_finite());
  s.require("features: all 32 named features strictly finite on hub-and-spoke city", fv_hub.all_finite());
  s.require("features: all 32 named features strictly finite on mixed city", fv_mixed.all_finite());

  // Family 1 mathematical bounds.
  s.require("Family 1: non-negative Shannon & conditional entropy with H(R|X) <= H(R) (woven)",
            fv_woven.rule_shannon_entropy >= 0.0 &&
                fv_woven.conditional_nt_entropy >= 0.0 &&
                fv_woven.conditional_nt_entropy <= fv_woven.rule_shannon_entropy + 1e-12);
  s.require("Family 1: non-negative Shannon & conditional entropy with H(R|X) <= H(R) (dendritic)",
            fv_dend.rule_shannon_entropy >= 0.0 &&
                fv_dend.conditional_nt_entropy >= 0.0 &&
                fv_dend.conditional_nt_entropy <= fv_dend.rule_shannon_entropy + 1e-12);
  s.require("Family 1: Chi-Geman consistency branching spectral radius < 1.0 (all archetypes)",
            fv_woven.branching_spectral_radius < 1.0 &&
                fv_dend.branching_spectral_radius < 1.0 &&
                fv_hub.branching_spectral_radius < 1.0 &&
                fv_mixed.branching_spectral_radius < 1.0,
            "rho_woven=" + std::to_string(fv_woven.branching_spectral_radius) +
                ", rho_dend=" + std::to_string(fv_dend.branching_spectral_radius));
  s.require("Family 1: non-negative KL divergence from configuration-model null",
            fv_woven.kl_div_from_null >= 0.0 && fv_dend.kl_div_from_null >= 0.0,
            "kl_woven=" + std::to_string(fv_woven.kl_div_from_null) +
                ", kl_dend=" + std::to_string(fv_dend.kl_div_from_null));
  s.require("Family 1: positive MDL bits/node and compression ratio",
            fv_woven.mdl_bits_per_node > 0.0 && fv_woven.mdl_compression_ratio > 0.0 &&
                fv_dend.mdl_bits_per_node > 0.0 && fv_dend.mdl_compression_ratio > 0.0);

  // Family 2 syntax-tree geometry checks.
  s.require("Family 2: woven syntax-tree fractal dim > 0 and Horton-Strahler R_B >= 2.0",
            fv_woven.syntax_tree_fractal_dim > 0.0 && fv_woven.horton_strahler_ratio >= 2.0,
            "d_B=" + std::to_string(fv_woven.syntax_tree_fractal_dim) +
                ", R_B=" + std::to_string(fv_woven.horton_strahler_ratio));
  s.require("Family 2: dendritic syntax-tree fractal dim > 0 and Horton-Strahler R_B >= 2.0",
            fv_dend.syntax_tree_fractal_dim > 0.0 && fv_dend.horton_strahler_ratio >= 2.0,
            "d_B=" + std::to_string(fv_dend.syntax_tree_fractal_dim) +
                ", R_B=" + std::to_string(fv_dend.horton_strahler_ratio));

  // Family 3 & 4 & 5 sharp woven vs dendritic contrasts (size-matched N = 64).
  s.require("contrast: woven has LOWER dendritic_cut_rule_fraction than dendritic sprawl",
            fv_woven.dendritic_cut_rule_fraction < fv_dend.dendritic_cut_rule_fraction,
            "woven=" + std::to_string(fv_woven.dendritic_cut_rule_fraction) +
                " vs dend=" + std::to_string(fv_dend.dendritic_cut_rule_fraction));
  s.require("contrast: woven has HIGHER mean_boundary_port_rank than dendritic sprawl",
            fv_woven.mean_boundary_port_rank > fv_dend.mean_boundary_port_rank,
            "woven=" + std::to_string(fv_woven.mean_boundary_port_rank) +
                " vs dend=" + std::to_string(fv_dend.mean_boundary_port_rank));
  s.require("contrast: woven has HIGHER positive_ricci_bridge_density than dendritic sprawl",
            fv_woven.positive_ricci_bridge_density > fv_dend.positive_ricci_bridge_density,
            "woven=" + std::to_string(fv_woven.positive_ricci_bridge_density) +
                " vs dend=" + std::to_string(fv_dend.positive_ricci_bridge_density));
  s.require("contrast: woven has HIGHER cross_type_triadic_rule_freq than dendritic sprawl",
            fv_woven.cross_type_triadic_rule_freq > fv_dend.cross_type_triadic_rule_freq,
            "woven=" + std::to_string(fv_woven.cross_type_triadic_rule_freq) +
                " vs dend=" + std::to_string(fv_dend.cross_type_triadic_rule_freq));
  s.require("contrast: woven has HIGHER civic_lifeline_redundancy_rate than dendritic sprawl",
            fv_woven.civic_lifeline_redundancy_rate > fv_dend.civic_lifeline_redundancy_rate,
            "woven=" + std::to_string(fv_woven.civic_lifeline_redundancy_rate) +
                " vs dend=" + std::to_string(fv_dend.civic_lifeline_redundancy_rate));
  s.require("contrast: woven has HIGHER mean_forman_ricci than dendritic sprawl",
            fv_woven.mean_forman_ricci > fv_dend.mean_forman_ricci,
            "woven=" + std::to_string(fv_woven.mean_forman_ricci) +
                " vs dend=" + std::to_string(fv_dend.mean_forman_ricci));
  s.require("contrast: woven has HIGHER cross_family_edge_mixing than dendritic sprawl",
            fv_woven.cross_family_edge_mixing > fv_dend.cross_family_edge_mixing,
            "woven=" + std::to_string(fv_woven.cross_family_edge_mixing) +
                " vs dend=" + std::to_string(fv_dend.cross_family_edge_mixing));
  s.require("contrast: woven has HIGHER l1_shannon_entropy than dendritic sprawl",
            fv_woven.l1_shannon_entropy > fv_dend.l1_shannon_entropy,
            "woven=" + std::to_string(fv_woven.l1_shannon_entropy) +
                " vs dend=" + std::to_string(fv_dend.l1_shannon_entropy));
  s.require("contrast: woven has HIGHER algebraic_connectivity_l2 than dendritic sprawl",
            fv_woven.algebraic_connectivity_l2 > fv_dend.algebraic_connectivity_l2,
            "woven=" + std::to_string(fv_woven.algebraic_connectivity_l2) +
                " vs dend=" + std::to_string(fv_dend.algebraic_connectivity_l2));
  s.require("contrast: woven has HIGHER schneider_r_targeted than dendritic sprawl",
            fv_woven.schneider_r_targeted > fv_dend.schneider_r_targeted,
            "woven=" + std::to_string(fv_woven.schneider_r_targeted) +
                " vs dend=" + std::to_string(fv_dend.schneider_r_targeted));
  s.require("contrast: woven has HIGHER schneider_r_random than dendritic sprawl",
            fv_woven.schneider_r_random > fv_dend.schneider_r_random,
            "woven=" + std::to_string(fv_woven.schneider_r_random) +
                " vs dend=" + std::to_string(fv_dend.schneider_r_random));
  s.require("contrast: woven has LOWER percolation_pc_final than dendritic sprawl",
            fv_woven.percolation_pc_final < fv_dend.percolation_pc_final,
            "woven=" + std::to_string(fv_woven.percolation_pc_final) +
                " vs dend=" + std::to_string(fv_dend.percolation_pc_final));
  s.require("contrast: woven has HIGHER gmcc_survival_final than dendritic sprawl",
            fv_woven.gmcc_survival_final > fv_dend.gmcc_survival_final,
            "woven=" + std::to_string(fv_woven.gmcc_survival_final) +
                " vs dend=" + std::to_string(fv_dend.gmcc_survival_final));
  s.require("contrast: woven has HIGHER lifeline_reachability_under_shock than dendritic sprawl",
            fv_woven.lifeline_reachability_under_shock > fv_dend.lifeline_reachability_under_shock,
            "woven=" + std::to_string(fv_woven.lifeline_reachability_under_shock) +
                " vs dend=" + std::to_string(fv_dend.lifeline_reachability_under_shock));

  // Verify Zipf slope <= 0 on multi-rule grammars and non-negative conditional ontological entropies.
  s.require("Family 3: Zipf slope <= 0 on woven and dendritic grammars",
            fv_woven.zipf_slope <= 1e-12 && fv_dend.zipf_slope <= 1e-12,
            "woven=" + std::to_string(fv_woven.zipf_slope) +
                ", dend=" + std::to_string(fv_dend.zipf_slope));
  s.require("Family 4: non-negative H(L2|L1) and H(L3|L2) across leaf modules",
            fv_woven.cond_entropy_l2_given_l1 >= 0.0 && fv_woven.cond_entropy_l3_given_l2 >= 0.0 &&
                fv_dend.cond_entropy_l2_given_l1 >= 0.0 && fv_dend.cond_entropy_l3_given_l2 >= 0.0);

  // ==========================================================================
  // 6. Causal Rule Ablation, Constructive Proceduralism & Bit-Exact Determinism
  // ==========================================================================
  {
    const CausalAblationReport ab_mixed =
        run_causal_rule_ablation(mixed_l1.grammar, 777ULL, 12, 64, PurposeMode::PreventiveUrbanDesign);
    s.require("causal ablation (mixed): firewall admitted", ab_mixed.firewall.admitted);
    s.require("causal ablation (mixed): constructive boost yields HIGHER Schneider R than ablated",
              ab_mixed.constructive_boost.schneider_r_targeted_mean >
                  ab_mixed.bridge_ablated.schneider_r_targeted_mean,
              "boost=" + std::to_string(ab_mixed.constructive_boost.schneider_r_targeted_mean) +
                  " vs ablated=" + std::to_string(ab_mixed.bridge_ablated.schneider_r_targeted_mean));
    s.require("causal ablation (mixed): constructive boost yields HIGHER GMCC survival than ablated",
              ab_mixed.constructive_boost.gmcc_survival_mean >
                  ab_mixed.bridge_ablated.gmcc_survival_mean,
              "boost=" + std::to_string(ab_mixed.constructive_boost.gmcc_survival_mean) +
                  " vs ablated=" + std::to_string(ab_mixed.bridge_ablated.gmcc_survival_mean));
    s.require("causal ablation (mixed): constructive boost yields LOWER percolation p_c than ablated",
              ab_mixed.constructive_boost.percolation_pc_mean <
                  ab_mixed.bridge_ablated.percolation_pc_mean,
              "boost=" + std::to_string(ab_mixed.constructive_boost.percolation_pc_mean) +
                  " vs ablated=" + std::to_string(ab_mixed.bridge_ablated.percolation_pc_mean));
    s.require("causal ablation (mixed): constructive boost yields HIGHER lifeline reach than ablated",
              ab_mixed.constructive_boost.lifeline_reach_mean >
                  ab_mixed.bridge_ablated.lifeline_reach_mean,
              "boost=" + std::to_string(ab_mixed.constructive_boost.lifeline_reach_mean) +
                  " vs ablated=" + std::to_string(ab_mixed.bridge_ablated.lifeline_reach_mean));
    s.require("causal ablation (mixed): deltas match cohort mean differences",
              std::fabs(ab_mixed.delta_r_targeted -
                        (ab_mixed.constructive_boost.schneider_r_targeted_mean -
                         ab_mixed.bridge_ablated.schneider_r_targeted_mean)) < 1e-12 &&
                  std::fabs(ab_mixed.delta_gmcc -
                            (ab_mixed.constructive_boost.gmcc_survival_mean -
                             ab_mixed.bridge_ablated.gmcc_survival_mean)) < 1e-12);

    const CausalAblationReport ab_woven =
        run_causal_rule_ablation(woven_l1.grammar, 888ULL, 10, 64, PurposeMode::LifelineRedundancyPlanning);
    s.require("causal ablation (woven): constructive boost > bridge ablated on Schneider R & GMCC",
              ab_woven.delta_r_targeted > 0.0 && ab_woven.delta_gmcc > 0.0,
              "dR=" + std::to_string(ab_woven.delta_r_targeted) +
                  ", dGMCC=" + std::to_string(ab_woven.delta_gmcc));

    // Bit-exact determinism of procedural city sampling.
    ProceduralOptions po{};
    po.seed = 987654321ULL;
    po.target_nodes = 60;
    po.bridge_boost = 2.0;
    po.dendritic_penalty = 2.0;
    po.lifeline_boost = 1.5;
    po.purpose = PurposeMode::EquitableCommonsAllocation;

    const ProceduralResult p_a = sample_resilient_city(mixed_l1.grammar, po);
    const ProceduralResult p_b = sample_resilient_city(mixed_l1.grammar, po);
    bool exact_coords = (p_a.graph.node_count() == p_b.graph.node_count());
    for (std::size_t i = 0; exact_coords && i < p_a.graph.node_count(); ++i) {
      if (p_a.graph.nodes[i].x != p_b.graph.nodes[i].x ||
          p_a.graph.nodes[i].y != p_b.graph.nodes[i].y ||
          p_a.graph.nodes[i].type != p_b.graph.nodes[i].type) {
        exact_coords = false;
      }
    }
    s.require("determinism: identical seed produces bit-identical sampled city",
              p_a.firewall.admitted && p_a.graph.node_count() >= 10 &&
                  p_a.rewrites == p_b.rewrites &&
                  p_a.graph.equals_typed(p_b.graph, 3, true) && exact_coords);

    // Bit-exact determinism of feature extraction.
    const DerivationFeatureVector fv_w2 = extract_derivation_features(woven, woven_l1, fopt);
    const auto nf1 = fv_woven.named_features();
    const auto nf2 = fv_w2.named_features();
    double max_fv_diff = 0.0;
    for (std::size_t i = 0; i < nf1.size(); ++i) {
      max_fv_diff = std::max(max_fv_diff, std::fabs(nf1[i].second - nf2[i].second));
    }
    s.check("determinism: identical seed yields bit-identical 32-feature vector", max_fv_diff, 0.0);
  }

  // ==========================================================================
  // 7. Section 3.6 Care-Ethics Firewall (Compile-Time & Runtime)
  // ==========================================================================
  {
    // Compile-time AdmittedUrbanPurposeGuard for all 4 admitted modes.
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
      s.require(std::string("firewall (runtime): admitted ") + v.code,
                v.admitted && has_cite);
    }
    for (PurposeMode m : refused_modes) {
      const FirewallVerdict v = evaluate_urban_grammar_firewall(m);
      const bool has_cite = std::string_view(v.citation).find(kSec36) != std::string_view::npos;
      s.require(std::string("firewall (runtime): refused ") + v.code,
                !v.admitted && has_cite);

      ProceduralOptions po{};
      po.seed = 42;
      po.target_nodes = 48;
      po.purpose = m;
      const ProceduralResult pr = sample_resilient_city(mixed_l1.grammar, po);
      s.require(std::string("firewall (generator gate): refuses ") + v.code,
                !pr.firewall.admitted && pr.graph.node_count() == 0 && pr.rewrites == 0);
    }

    // Unrecognized enum value refused cleanly.
    const FirewallVerdict v_unk =
        evaluate_urban_grammar_firewall(static_cast<PurposeMode>(99));
    s.require("firewall (runtime): unknown PurposeMode refused with Section 3.6 citation",
              !v_unk.admitted &&
                  std::string_view(v_unk.citation).find(kSec36) != std::string_view::npos);

    // Causal ablation also enforces firewall gate.
    const CausalAblationReport ref_ab =
        run_causal_rule_ablation(mixed_l1.grammar, 11ULL, 4, 40, PurposeMode::InsuranceRedlining);
    s.require("firewall (ablation gate): refuses InsuranceRedlining with zero samples",
              !ref_ab.firewall.admitted && ref_ab.baseline.mean_nodes == 0.0);

    // Attribute name guard.
    s.require("firewall (attribute guard): blocks protected/coercive identifiers",
              has_prohibited_attribute_name("race") &&
                  has_prohibited_attribute_name("ethnicity_pct") &&
                  has_prohibited_attribute_name("creditScore") &&
                  has_prohibited_attribute_name("redline_grade") &&
                  has_prohibited_attribute_name("eviction_target"));
    s.require("firewall (attribute guard): admits urban morphology & infrastructure indicators",
              !has_prohibited_attribute_name("lifeline_criticality") &&
                  !has_prohibited_attribute_name("street_connectivity") &&
                  !has_prohibited_attribute_name("blue_green_buffer") &&
                  !has_prohibited_attribute_name("civic_commons_access"));
  }

  return s.done();
}
