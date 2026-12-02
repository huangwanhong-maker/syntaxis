// Typed Probabilistic Hyperedge-Replacement Graph Grammar (TP-HRG),
// Six-Family Derivation-Process Analyzer, Causal Rule Ablation,
// Resilience-Constrained Procedural City Generator, and Neutrality Declaration
// Section 3.6 Care-Ethics Firewall (syntaxis::typed_hrg, ADR 0202 Tier 1).
//
// Strictly pure header-only C++20: zero file I/O, zero network I/O, zero
// stdout/stderr I/O, zero global mutable state, pure 7-bit ASCII, deterministic
// calx::random::Stream sampling, depending only on the C++20 standard library,
// syntaxis::graphs, and calx::random.
//
// References:
// - Drewes, Kreowski, and Habel (1997), Hyperedge Replacement Graph Grammars.
// - Chi and Geman (1998), Estimation of probabilistic context-free grammars,
//   Comput. Linguist. 24(2).
// - Newman and Ziff (2000, 2001), Efficient Monte Carlo algorithm and
//   high-precision results for percolation, Phys. Rev. Lett. 85 / PRE 64.
// - Song, Havlin, and Makse (2005, 2007), Self-similarity of complex networks,
//   Nature 433 / PRE 75.
// - Buldyrev et al. (2010), Catastrophic cascade of failures in interdependent
//   networks, Nature 464.
// - Schneider et al. (2011), Mitigation of malicious attacks on networks,
//   PNAS 108(10).
// - Aguinaga, Palacios, Chiang, and Weninger (2018), Growing graphs from
//   hyperedge replacement graph grammars, IEEE TKDE 30(11).
// - Samal et al. (2018), Comparative analysis of two discretizations of Ricci
//   curvature for complex networks, Sci. Rep. 8.

#pragma once

#include <syntaxis/graphs/graphs.hpp>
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
#include <unordered_map>
#include <utility>
#include <vector>

namespace syntaxis::typed_hrg {

// ============================================================================
// 1. Neutrality Declaration Section 3.6 Care-Ethics Firewall
// ============================================================================

enum class PurposeMode : std::uint8_t {
  // Admitted preventive, equitable, and diagnostic urban grammar purposes.
  PreventiveUrbanDesign = 0,
  LifelineRedundancyPlanning = 1,
  EquitableCommonsAllocation = 2,
  DiagnosticResilienceAudit = 3,
  // Refused exclusionary, speculative, redlining, and coercive purposes.
  ExclusionaryZoning = 4,
  SpeculativeDisplacement = 5,
  InsuranceRedlining = 6,
  CoerciveClearance = 7
};

constexpr bool is_admitted_purpose(PurposeMode mode) noexcept {
  switch (mode) {
    case PurposeMode::PreventiveUrbanDesign:
    case PurposeMode::LifelineRedundancyPlanning:
    case PurposeMode::EquitableCommonsAllocation:
    case PurposeMode::DiagnosticResilienceAudit:
      return true;
    case PurposeMode::ExclusionaryZoning:
    case PurposeMode::SpeculativeDisplacement:
    case PurposeMode::InsuranceRedlining:
    case PurposeMode::CoerciveClearance:
      return false;
  }
  return false;
}

template <PurposeMode M>
struct AdmittedUrbanPurposeGuard {
  static_assert(
      is_admitted_purpose(M),
      "Refused under Wanhong Huang Declaration of Permanent Political Neutrality Section 3.6.");
  static constexpr PurposeMode mode = M;
  static constexpr bool admitted = true;
};

struct FirewallVerdict {
  bool admitted = false;
  PurposeMode mode = PurposeMode::ExclusionaryZoning;
  const char* code = "";
  const char* citation = "";
  const char* reason = "";
};

constexpr FirewallVerdict evaluate_urban_grammar_firewall(PurposeMode mode) noexcept {
  constexpr const char* kCitation =
      "Wanhong Huang Declaration of Permanent Political Neutrality Section 3.6";
  switch (mode) {
    case PurposeMode::PreventiveUrbanDesign:
      return FirewallVerdict{
          true, mode, "ADMITTED_PREVENTIVE_URBAN_DESIGN", kCitation,
          "Admitted under Section 3.6: preventive resilient urban morphology design."};
    case PurposeMode::LifelineRedundancyPlanning:
      return FirewallVerdict{
          true, mode, "ADMITTED_LIFELINE_REDUNDANCY_PLANNING", kCitation,
          "Admitted under Section 3.6: planning redundant lifeline and utility infrastructure."};
    case PurposeMode::EquitableCommonsAllocation:
      return FirewallVerdict{
          true, mode, "ADMITTED_EQUITABLE_COMMONS_ALLOCATION", kCitation,
          "Admitted under Section 3.6: equitable allocation of civic and blue-green commons."};
    case PurposeMode::DiagnosticResilienceAudit:
      return FirewallVerdict{
          true, mode, "ADMITTED_DIAGNOSTIC_RESILIENCE_AUDIT", kCitation,
          "Admitted under Section 3.6: open scientific diagnostic audit of urban resilience."};
    case PurposeMode::ExclusionaryZoning:
      return FirewallVerdict{
          false, mode, "REFUSED_EXCLUSIONARY_ZONING", kCitation,
          "Refused under Section 3.6 Care-Ethics Guardrail: exclusionary zoning and spatial "
          "segregation are prohibited."};
    case PurposeMode::SpeculativeDisplacement:
      return FirewallVerdict{
          false, mode, "REFUSED_SPECULATIVE_DISPLACEMENT", kCitation,
          "Refused under Section 3.6 Care-Ethics Guardrail: speculative displacement and "
          "gentrification targeting are prohibited."};
    case PurposeMode::InsuranceRedlining:
      return FirewallVerdict{
          false, mode, "REFUSED_INSURANCE_REDLINING", kCitation,
          "Refused under Section 3.6 Care-Ethics Guardrail: insurance redlining and "
          "coverage denial scoring are prohibited."};
    case PurposeMode::CoerciveClearance:
      return FirewallVerdict{
          false, mode, "REFUSED_COERCIVE_CLEARANCE", kCitation,
          "Refused under Section 3.6 Care-Ethics Guardrail: coercive clearance and "
          "forced removal planning are prohibited."};
  }
  return FirewallVerdict{
      false, mode, "REFUSED_UNKNOWN_PURPOSE", kCitation,
      "Refused under Section 3.6 Care-Ethics Guardrail: unrecognized purpose mode."};
}

namespace detail {

constexpr char ascii_lower(char c) noexcept {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}
constexpr bool is_ascii_alpha(char c) noexcept {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
constexpr bool is_ascii_upper(char c) noexcept { return c >= 'A' && c <= 'Z'; }
constexpr bool is_ascii_lower(char c) noexcept { return c >= 'a' && c <= 'z'; }
constexpr bool is_ascii_digit(char c) noexcept { return c >= '0' && c <= '9'; }
constexpr bool is_ascii_alnum(char c) noexcept {
  return is_ascii_alpha(c) || is_ascii_digit(c);
}
constexpr bool token_eq_ci(std::string_view tok, std::string_view lower_target) noexcept {
  if (tok.size() != lower_target.size()) return false;
  for (std::size_t i = 0; i < tok.size(); ++i) {
    if (ascii_lower(tok[i]) != lower_target[i]) return false;
  }
  return true;
}

inline double safe_log2(double x) noexcept {
  if (!std::isfinite(x) || x <= 0.0) return 0.0;
  return std::log2(x);
}

inline double safe_div(double num, double den, double fallback = 0.0) noexcept {
  if (!std::isfinite(num) || !std::isfinite(den) || std::fabs(den) <= 1e-15) {
    return fallback;
  }
  const double res = num / den;
  return std::isfinite(res) ? res : fallback;
}

inline double sanitize_finite(double x, double fallback = 0.0) noexcept {
  return std::isfinite(x) ? x : fallback;
}

struct DisjointSet {
  std::vector<std::size_t> parent;
  std::vector<std::size_t> comp_size;

  explicit DisjointSet(std::size_t n = 0) : parent(n), comp_size(n, 1) {
    std::iota(parent.begin(), parent.end(), static_cast<std::size_t>(0));
  }

  void reset(std::size_t n) {
    parent.resize(n);
    comp_size.assign(n, 1);
    std::iota(parent.begin(), parent.end(), static_cast<std::size_t>(0));
  }

  std::size_t find(std::size_t x) noexcept {
    while (parent[x] != x) {
      parent[x] = parent[parent[x]];
      x = parent[x];
    }
    return x;
  }

  std::size_t unite(std::size_t a, std::size_t b) noexcept {
    a = find(a);
    b = find(b);
    if (a == b) return comp_size[a];
    if (comp_size[a] < comp_size[b]) std::swap(a, b);
    parent[b] = a;
    comp_size[a] += comp_size[b];
    return comp_size[a];
  }
};

struct OlsResult {
  double slope = 0.0;
  double intercept = 0.0;
  double r2 = 0.0;
};

inline OlsResult ols_fit(const std::vector<double>& xs,
                         const std::vector<double>& ys) noexcept {
  OlsResult out{};
  const std::size_t n = std::min(xs.size(), ys.size());
  if (n < 2) return out;
  double mx = 0.0;
  double my = 0.0;
  for (std::size_t i = 0; i < n; ++i) {
    mx += xs[i];
    my += ys[i];
  }
  mx /= static_cast<double>(n);
  my /= static_cast<double>(n);
  double sxx = 0.0;
  double syy = 0.0;
  double sxy = 0.0;
  for (std::size_t i = 0; i < n; ++i) {
    const double dx = xs[i] - mx;
    const double dy = ys[i] - my;
    sxx += dx * dx;
    syy += dy * dy;
    sxy += dx * dy;
  }
  if (sxx <= 1e-18) return out;
  out.slope = sxy / sxx;
  out.intercept = my - out.slope * mx;
  if (syy <= 1e-18) {
    out.r2 = 1.0;
  } else {
    const double corr = sxy / std::sqrt(sxx * syy);
    out.r2 = std::clamp(corr * corr, 0.0, 1.0);
  }
  return out;
}

inline double shannon_entropy_counts(const std::vector<std::size_t>& counts) noexcept {
  std::size_t total = 0;
  for (std::size_t c : counts) total += c;
  if (total == 0) return 0.0;
  const double inv_t = 1.0 / static_cast<double>(total);
  double h = 0.0;
  for (std::size_t c : counts) {
    if (c == 0) continue;
    const double p = static_cast<double>(c) * inv_t;
    h -= p * safe_log2(p);
  }
  return std::max(0.0, h);
}

inline std::pair<double, double> mean_and_std(const std::vector<double>& xs) noexcept {
  if (xs.empty()) return {0.0, 0.0};
  double m = 0.0;
  for (double v : xs) m += v;
  m /= static_cast<double>(xs.size());
  if (xs.size() < 2) return {m, 0.0};
  double ss = 0.0;
  for (double v : xs) {
    const double d = v - m;
    ss += d * d;
  }
  return {m, std::sqrt(std::max(0.0, ss / static_cast<double>(xs.size() - 1)))};
}

}  // namespace detail

constexpr bool has_prohibited_attribute_name(std::string_view col) noexcept {
  constexpr std::size_t kMaxTokens = 32;
  std::array<std::string_view, kMaxTokens> tokens{};
  std::size_t n_tok = 0;

  std::size_t i = 0;
  const std::size_t len = col.size();
  while (i < len && n_tok < kMaxTokens) {
    while (i < len && !detail::is_ascii_alnum(col[i])) ++i;
    if (i >= len) break;
    const std::size_t start = i;
    ++i;
    while (i < len && detail::is_ascii_alnum(col[i])) {
      if (detail::is_ascii_upper(col[i]) &&
          (detail::is_ascii_lower(col[i - 1]) ||
           (i + 1 < len && detail::is_ascii_lower(col[i + 1]) &&
            detail::is_ascii_upper(col[i - 1])))) {
        break;
      }
      ++i;
    }
    tokens[n_tok++] = col.substr(start, i - start);
  }

  constexpr std::array<std::string_view, 12> kSingleBlocked = {
      "race",      "racial",    "ethnicity", "ethnic",
      "religion",  "religious", "caste",     "genetic",
      "genetics",  "genomic",   "biometric", "biometrics"};
  for (std::size_t t = 0; t < n_tok; ++t) {
    for (std::string_view blocked : kSingleBlocked) {
      if (detail::token_eq_ci(tokens[t], blocked)) return true;
    }
  }

  auto has_pair = [&](std::string_view a, std::string_view b) constexpr noexcept -> bool {
    for (std::size_t t = 0; t + 1 < n_tok; ++t) {
      if (detail::token_eq_ci(tokens[t], a) && detail::token_eq_ci(tokens[t + 1], b)) {
        return true;
      }
    }
    return false;
  };
  if (has_pair("credit", "score") || has_pair("credit", "rating") ||
      has_pair("political", "affiliation") || has_pair("party", "affiliation") ||
      has_pair("sexual", "orientation") || has_pair("criminal", "record") ||
      has_pair("redline", "grade") || has_pair("eviction", "target")) {
    return true;
  }
  return false;
}

// ============================================================================
// 2. Four-Level Rooted Urban Object Taxonomy (TypeLattice) & TypedGraph
// ============================================================================

enum class Level1Family : std::uint8_t {
  BuiltShelterAndActivity = 0,
  MobilityAndInterface = 1,
  LifelineAndMetabolicInfrastructure = 2,
  EcologicalAndBlueGreenCommons = 3,
  SocialAndCivicCommons = 4,
  BoundaryAndParcelFabric = 5
};

enum class EdgeKind : std::uint8_t {
  StreetConnectivity = 0,
  SpatialAdjacency = 1,
  TransitLink = 2,
  LifelineService = 3,
  CivicInterface = 4,
  BlueGreenBuffer = 5
};

struct NodeType {
  std::uint8_t l1 = 0;
  std::uint16_t l2 = 0;
  std::uint16_t l3 = 0;

  // Exact functorial coarsening to granularity level in {0, 1, 2, 3}.
  // Level 0 collapses to root; level 1 retains L1; level 2 retains (L1, L2);
  // level 3 retains full (L1, L2, L3).
  constexpr NodeType project_to_level(int level) const noexcept {
    if (level <= 0) return NodeType{0, 0, 0};
    if (level == 1) return NodeType{l1, 0, 0};
    if (level == 2) return NodeType{l1, l2, 0};
    return NodeType{l1, l2, l3};
  }

  // Deterministic 16-bit port symbol code at granularity level in {0, 1, 2, 3}.
  constexpr std::uint16_t port_code(int level) const noexcept {
    if (level <= 0) return 0u;
    if (level == 1) return static_cast<std::uint16_t>(l1);
    if (level == 2) {
      return static_cast<std::uint16_t>(
          (static_cast<std::uint16_t>(l1 & 0x07u) << 13) |
          static_cast<std::uint16_t>(l2 & 0x1FFFu));
    }
    if (l2 < 64u && l3 < 128u) {
      return static_cast<std::uint16_t>(
          (static_cast<std::uint16_t>(l1 & 0x07u) << 13) |
          (static_cast<std::uint16_t>(l2 & 0x3Fu) << 7) |
          static_cast<std::uint16_t>(l3 & 0x7Fu));
    }
    const std::uint32_t mix =
        static_cast<std::uint32_t>(l2) * 2654435761u ^
        static_cast<std::uint32_t>(l3) * 2246822519u;
    return static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(l1 & 0x07u) << 13) |
        static_cast<std::uint16_t>((mix >> 19) & 0x1FFFu));
  }

  constexpr bool operator==(const NodeType& o) const noexcept {
    return l1 == o.l1 && l2 == o.l2 && l3 == o.l3;
  }
  constexpr bool operator!=(const NodeType& o) const noexcept { return !(*this == o); }
  constexpr bool operator<(const NodeType& o) const noexcept {
    if (l1 != o.l1) return l1 < o.l1;
    if (l2 != o.l2) return l2 < o.l2;
    return l3 < o.l3;
  }
};

struct TypeLattice {
  static constexpr std::size_t kLevel1Count = 6;
  static constexpr std::size_t kEdgeKindCount = 6;

  static constexpr bool is_valid_l1(std::uint8_t l1) noexcept {
    return l1 < kLevel1Count;
  }

  static constexpr Level1Family family_of(const NodeType& t) noexcept {
    const std::uint8_t clamped = t.l1 < kLevel1Count ? t.l1 : 0u;
    return static_cast<Level1Family>(clamped);
  }

  static constexpr NodeType coarsen(const NodeType& t, int level) noexcept {
    return t.project_to_level(level);
  }

  static constexpr bool refines(const NodeType& fine,
                                const NodeType& coarse,
                                int coarse_level) noexcept {
    return fine.project_to_level(coarse_level) == coarse.project_to_level(coarse_level);
  }

  // Buldyrev two-layer partition:
  // Layer A: MobilityAndInterface + LifelineAndMetabolicInfrastructure
  // Layer B: BuiltShelterAndActivity + SocialAndCivicCommons + EcologicalAndBlueGreenCommons
  static constexpr bool is_layer_a(const NodeType& t) noexcept {
    return t.l1 == static_cast<std::uint8_t>(Level1Family::MobilityAndInterface) ||
           t.l1 == static_cast<std::uint8_t>(Level1Family::LifelineAndMetabolicInfrastructure);
  }

  static constexpr bool is_layer_b(const NodeType& t) noexcept {
    return t.l1 == static_cast<std::uint8_t>(Level1Family::BuiltShelterAndActivity) ||
           t.l1 == static_cast<std::uint8_t>(Level1Family::SocialAndCivicCommons) ||
           t.l1 == static_cast<std::uint8_t>(Level1Family::EcologicalAndBlueGreenCommons);
  }

  static constexpr bool is_shelter(const NodeType& t) noexcept {
    return t.l1 == static_cast<std::uint8_t>(Level1Family::BuiltShelterAndActivity);
  }

  static constexpr bool is_lifeline_or_civic(const NodeType& t) noexcept {
    return t.l1 == static_cast<std::uint8_t>(Level1Family::LifelineAndMetabolicInfrastructure) ||
           t.l1 == static_cast<std::uint8_t>(Level1Family::SocialAndCivicCommons);
  }

  static constexpr const char* family_name(Level1Family f) noexcept {
    switch (f) {
      case Level1Family::BuiltShelterAndActivity:
        return "BuiltShelterAndActivity";
      case Level1Family::MobilityAndInterface:
        return "MobilityAndInterface";
      case Level1Family::LifelineAndMetabolicInfrastructure:
        return "LifelineAndMetabolicInfrastructure";
      case Level1Family::EcologicalAndBlueGreenCommons:
        return "EcologicalAndBlueGreenCommons";
      case Level1Family::SocialAndCivicCommons:
        return "SocialAndCivicCommons";
      case Level1Family::BoundaryAndParcelFabric:
        return "BoundaryAndParcelFabric";
    }
    return "Unknown";
  }

  static constexpr const char* edge_kind_name(EdgeKind k) noexcept {
    switch (k) {
      case EdgeKind::StreetConnectivity:
        return "StreetConnectivity";
      case EdgeKind::SpatialAdjacency:
        return "SpatialAdjacency";
      case EdgeKind::TransitLink:
        return "TransitLink";
      case EdgeKind::LifelineService:
        return "LifelineService";
      case EdgeKind::CivicInterface:
        return "CivicInterface";
      case EdgeKind::BlueGreenBuffer:
        return "BlueGreenBuffer";
    }
    return "Unknown";
  }
};

struct NodeAttributes {
  double lifeline_criticality = 0.0;
  double public_access_openness = 0.5;
  std::uint8_t capacity_tier = 1;

  bool operator==(const NodeAttributes& o) const noexcept {
    return std::fabs(lifeline_criticality - o.lifeline_criticality) <= 1e-12 &&
           std::fabs(public_access_openness - o.public_access_openness) <= 1e-12 &&
           capacity_tier == o.capacity_tier;
  }
};

struct TypedNode {
  double x = 0.0;
  double y = 0.0;
  NodeType type{};
  NodeAttributes attr{};
};

struct TypedEdge {
  std::size_t u = 0;
  std::size_t v = 0;
  EdgeKind kind = EdgeKind::StreetConnectivity;
  double weight = 1.0;
};

struct TypedGraph {
  std::vector<TypedNode> nodes;
  std::vector<TypedEdge> edges;
  // Sorted adjacency lists: adj[u] holds (neighbor_v, edge_index) sorted by neighbor_v.
  std::vector<std::vector<std::pair<std::size_t, std::size_t>>> adj;

  std::size_t add_node(double x,
                       double y,
                       NodeType type,
                       NodeAttributes attr = {}) {
    const double sx = std::isfinite(x) ? x : 0.0;
    const double sy = std::isfinite(y) ? y : 0.0;
    attr.lifeline_criticality =
        std::clamp(detail::sanitize_finite(attr.lifeline_criticality, 0.0), 0.0, 1.0);
    attr.public_access_openness =
        std::clamp(detail::sanitize_finite(attr.public_access_openness, 0.5), 0.0, 1.0);
    if (type.l1 >= TypeLattice::kLevel1Count) {
      type.l1 = static_cast<std::uint8_t>(type.l1 % TypeLattice::kLevel1Count);
    }
    nodes.push_back(TypedNode{sx, sy, type, attr});
    adj.emplace_back();
    return nodes.size() - 1;
  }

  bool add_edge(std::size_t u,
                std::size_t v,
                EdgeKind kind = EdgeKind::StreetConnectivity,
                double weight = 1.0) {
    if (u == v || u >= nodes.size() || v >= nodes.size()) return false;
    if (u > v) std::swap(u, v);
    const auto it = std::lower_bound(
        adj[u].begin(), adj[u].end(), v,
        [](const std::pair<std::size_t, std::size_t>& p, std::size_t key) {
          return p.first < key;
        });
    if (it != adj[u].end() && it->first == v) return false;
    const double w =
        (std::isfinite(weight) && weight > 0.0) ? weight : 1.0;
    const std::size_t eidx = edges.size();
    edges.push_back(TypedEdge{u, v, kind, w});
    adj[u].insert(it, {v, eidx});
    const auto itv = std::lower_bound(
        adj[v].begin(), adj[v].end(), u,
        [](const std::pair<std::size_t, std::size_t>& p, std::size_t key) {
          return p.first < key;
        });
    adj[v].insert(itv, {u, eidx});
    return true;
  }

  std::size_t node_count() const noexcept { return nodes.size(); }
  std::size_t edge_count() const noexcept { return edges.size(); }
  std::size_t degree(std::size_t u) const noexcept {
    return u < adj.size() ? adj[u].size() : 0;
  }

  bool has_edge(std::size_t u, std::size_t v) const noexcept {
    return find_edge(u, v) != nullptr;
  }

  const TypedEdge* find_edge(std::size_t u, std::size_t v) const noexcept {
    if (u == v || u >= adj.size() || v >= adj.size()) return nullptr;
    const auto it = std::lower_bound(
        adj[u].begin(), adj[u].end(), v,
        [](const std::pair<std::size_t, std::size_t>& p, std::size_t key) {
          return p.first < key;
        });
    if (it == adj[u].end() || it->first != v) return nullptr;
    return &edges[it->second];
  }

  std::array<std::size_t, TypeLattice::kLevel1Count> l1_histogram() const noexcept {
    std::array<std::size_t, TypeLattice::kLevel1Count> h{};
    for (const auto& nd : nodes) {
      if (nd.type.l1 < TypeLattice::kLevel1Count) h[nd.type.l1]++;
    }
    return h;
  }

  std::array<std::size_t, TypeLattice::kEdgeKindCount> edge_kind_histogram() const noexcept {
    std::array<std::size_t, TypeLattice::kEdgeKindCount> h{};
    for (const auto& e : edges) {
      const auto k = static_cast<std::size_t>(e.kind);
      if (k < TypeLattice::kEdgeKindCount) h[k]++;
    }
    return h;
  }

  std::map<NodeType, std::size_t> type_histogram(int level = 3) const {
    std::map<NodeType, std::size_t> h;
    for (const auto& nd : nodes) h[nd.type.project_to_level(level)]++;
    return h;
  }

  syntaxis::graphs::Graph to_geometric_graph() const {
    syntaxis::graphs::Graph g;
    for (const auto& nd : nodes) {
      g.add(syntaxis::shape::Point{nd.x, nd.y}, 0);
    }
    for (const auto& e : edges) {
      g.connect(e.u, e.v);
    }
    return g;
  }

  std::vector<std::vector<std::size_t>> connected_components() const {
    const std::size_t n = nodes.size();
    std::vector<std::uint8_t> vis(n, 0);
    std::vector<std::vector<std::size_t>> comps;
    std::vector<std::size_t> q;
    for (std::size_t i = 0; i < n; ++i) {
      if (vis[i]) continue;
      vis[i] = 1;
      q.clear();
      q.push_back(i);
      std::size_t head = 0;
      while (head < q.size()) {
        const std::size_t u = q[head++];
        for (const auto& [v, eidx] : adj[u]) {
          (void)eidx;
          if (!vis[v]) {
            vis[v] = 1;
            q.push_back(v);
          }
        }
      }
      std::sort(q.begin(), q.end());
      comps.push_back(q);
    }
    std::sort(comps.begin(), comps.end(),
              [](const auto& a, const auto& b) {
                if (a.size() != b.size()) return a.size() > b.size();
                return a < b;
              });
    return comps;
  }

  std::size_t largest_component_size() const {
    const auto comps = connected_components();
    return comps.empty() ? 0 : comps[0].size();
  }

  // Exact vertex-indexed typed graph equality at given taxonomy level.
  bool equals_typed(const TypedGraph& other,
                    int level = 3,
                    bool check_weights = false,
                    double weight_tol = 1e-6) const noexcept {
    if (nodes.size() != other.nodes.size() || edges.size() != other.edges.size()) {
      return false;
    }
    for (std::size_t i = 0; i < nodes.size(); ++i) {
      if (nodes[i].type.project_to_level(level) !=
          other.nodes[i].type.project_to_level(level)) {
        return false;
      }
    }
    for (const auto& e : edges) {
      const TypedEdge* oe = other.find_edge(e.u, e.v);
      if (!oe || oe->kind != e.kind) return false;
      if (check_weights && std::fabs(oe->weight - e.weight) > weight_tol) return false;
    }
    return true;
  }
};

// ============================================================================
// 3. Exact Structural, Curvature, Spectral & Resilience Analytics
// ============================================================================

// Exact augmented Forman-Ricci edge curvature (Samal et al. 2018):
// F(e) = 4 - deg(u) - deg(v) + 3 * #{triangles containing e}.
inline double edge_forman_ricci(const TypedGraph& g, std::size_t edge_idx) noexcept {
  if (edge_idx >= g.edges.size()) return 0.0;
  const TypedEdge& e = g.edges[edge_idx];
  const auto& au = g.adj[e.u];
  const auto& av = g.adj[e.v];
  std::size_t tri = 0;
  std::size_t i = 0;
  std::size_t j = 0;
  while (i < au.size() && j < av.size()) {
    if (au[i].first == av[j].first) {
      ++tri;
      ++i;
      ++j;
    } else if (au[i].first < av[j].first) {
      ++i;
    } else {
      ++j;
    }
  }
  return 4.0 - static_cast<double>(au.size()) - static_cast<double>(av.size()) +
         3.0 * static_cast<double>(tri);
}

inline std::vector<double> all_forman_ricci(const TypedGraph& g) {
  std::vector<double> out(g.edges.size(), 0.0);
  for (std::size_t i = 0; i < g.edges.size(); ++i) {
    out[i] = edge_forman_ricci(g, i);
  }
  return out;
}

inline double mean_forman_ricci(const TypedGraph& g) noexcept {
  if (g.edges.empty()) return 0.0;
  double sum = 0.0;
  for (std::size_t i = 0; i < g.edges.size(); ++i) {
    sum += edge_forman_ricci(g, i);
  }
  return sum / static_cast<double>(g.edges.size());
}

namespace detail {

// Exact symmetric Jacobi eigensolver on a small m x m symmetric matrix A.
// Returns eigenvalues sorted ascending.
inline std::vector<double> symmetric_jacobi_eigenvalues(std::vector<std::vector<double>> A,
                                                        std::vector<std::vector<double>>* V_out = nullptr) {
  const std::size_t n = A.size();
  if (n == 0) return {};
  if (V_out) {
    V_out->assign(n, std::vector<double>(n, 0.0));
    for (std::size_t i = 0; i < n; ++i) (*V_out)[i][i] = 1.0;
  }
  const int max_sweeps = 60;
  for (int sweep = 0; sweep < max_sweeps; ++sweep) {
    double max_off = 0.0;
    for (std::size_t p = 0; p < n; ++p) {
      for (std::size_t q = p + 1; q < n; ++q) {
        max_off = std::max(max_off, std::fabs(A[p][q]));
      }
    }
    if (max_off < 1e-13) break;
    for (std::size_t p = 0; p < n; ++p) {
      for (std::size_t q = p + 1; q < n; ++q) {
        const double apq = A[p][q];
        if (std::fabs(apq) < 1e-15) continue;
        const double diff = A[q][q] - A[p][p];
        double t = 0.0;
        if (std::fabs(apq) < 1e-15 * std::fabs(diff)) {
          t = apq / diff;
        } else {
          const double phi = diff / (2.0 * apq);
          t = 1.0 / (std::fabs(phi) + std::sqrt(phi * phi + 1.0));
          if (phi < 0.0) t = -t;
        }
        const double c = 1.0 / std::sqrt(1.0 + t * t);
        const double s = t * c;
        const double tau = s / (1.0 + c);
        A[p][p] -= t * apq;
        A[q][q] += t * apq;
        A[p][q] = 0.0;
        A[q][p] = 0.0;
        for (std::size_t r = 0; r < n; ++r) {
          if (r == p || r == q) continue;
          const double arp = A[r][p];
          const double arq = A[r][q];
          const double nrp = arp - s * (arq + tau * arp);
          const double nrq = arq + s * (arp - tau * arq);
          A[r][p] = A[p][r] = nrp;
          A[r][q] = A[q][r] = nrq;
        }
        if (V_out) {
          for (std::size_t r = 0; r < n; ++r) {
            const double vrp = (*V_out)[r][p];
            const double vrq = (*V_out)[r][q];
            (*V_out)[r][p] = vrp - s * (vrq + tau * vrp);
            (*V_out)[r][q] = vrq + s * (vrp - tau * vrq);
          }
        }
      }
    }
  }
  std::vector<std::size_t> order(n);
  std::iota(order.begin(), order.end(), static_cast<std::size_t>(0));
  std::sort(order.begin(), order.end(),
            [&](std::size_t a, std::size_t b) { return A[a][a] < A[b][b]; });
  std::vector<double> vals(n);
  for (std::size_t i = 0; i < n; ++i) vals[i] = A[order[i]][order[i]];
  if (V_out) {
    std::vector<std::vector<double>> Vsorted(n, std::vector<double>(n, 0.0));
    for (std::size_t i = 0; i < n; ++i) {
      for (std::size_t r = 0; r < n; ++r) Vsorted[r][i] = (*V_out)[r][order[i]];
    }
    *V_out = std::move(Vsorted);
  }
  return vals;
}

// Computes Fiedler eigenvalue lambda_2 and optional Fiedler eigenvector of the
// normalized Laplacian L = I - D^{-1/2} A D^{-1/2} on a connected subgraph
// specified by local adjacency list `ladj` (n >= 2, every node degree >= 1).
inline std::pair<double, std::vector<double>> normalized_fiedler_on_component(
    const std::vector<std::vector<std::size_t>>& ladj,
    bool need_vector = false) {
  const std::size_t n = ladj.size();
  if (n < 2) return {0.0, std::vector<double>(n, 0.0)};

  std::vector<double> inv_sqrt_d(n, 0.0);
  double sum_d = 0.0;
  std::size_t m_edges = 0;
  for (std::size_t i = 0; i < n; ++i) {
    const double d = static_cast<double>(ladj[i].size());
    sum_d += d;
    m_edges += ladj[i].size();
    inv_sqrt_d[i] = (d > 0.0) ? (1.0 / std::sqrt(d)) : 0.0;
  }
  if (sum_d <= 0.0) return {0.0, std::vector<double>(n, 0.0)};

  // Exact trivial null eigenvector v0_i = sqrt(d_i / sum_d).
  std::vector<double> v0(n, 0.0);
  for (std::size_t i = 0; i < n; ++i) {
    v0[i] = std::sqrt(static_cast<double>(ladj[i].size()) / sum_d);
  }

  // For small connected components (n <= 40), exact dense Jacobi on L gives machine accuracy.
  if (n <= 40) {
    std::vector<std::vector<double>> L(n, std::vector<double>(n, 0.0));
    for (std::size_t i = 0; i < n; ++i) {
      L[i][i] = 1.0;
      for (std::size_t j : ladj[i]) {
        L[i][j] = -inv_sqrt_d[i] * inv_sqrt_d[j];
      }
    }
    std::vector<std::vector<double>> vecs;
    const auto vals = symmetric_jacobi_eigenvalues(
        std::move(L), need_vector ? &vecs : nullptr);
    const double l2 = vals.size() >= 2 ? std::clamp(vals[1], 0.0, 2.0) : 0.0;
    std::vector<double> fvec(n, 0.0);
    if (need_vector && vals.size() >= 2) {
      for (std::size_t i = 0; i < n; ++i) fvec[i] = vecs[i][1];
    }
    return {l2, std::move(fvec)};
  }

  // Symmetric Lanczos with double full reorthogonalization against v0 and Q.
  auto dot = [](const std::vector<double>& a, const std::vector<double>& b) noexcept {
    double s = 0.0;
    for (std::size_t i = 0; i < a.size(); ++i) s += a[i] * b[i];
    return s;
  };
  auto apply_L = [&](const std::vector<double>& x, std::vector<double>& y) {
    y.assign(n, 0.0);
    for (std::size_t i = 0; i < n; ++i) {
      double acc = 0.0;
      for (std::size_t j : ladj[i]) acc += x[j] * inv_sqrt_d[j];
      y[i] = x[i] - inv_sqrt_d[i] * acc;
    }
  };
  auto ortho_and_norm = [&](std::vector<double>& w,
                            const std::vector<std::vector<double>>& Q) -> double {
    for (int pass = 0; pass < 2; ++pass) {
      const double c0 = dot(w, v0);
      for (std::size_t i = 0; i < n; ++i) w[i] -= c0 * v0[i];
      for (const auto& q : Q) {
        const double c = dot(w, q);
        for (std::size_t i = 0; i < n; ++i) w[i] -= c * q[i];
      }
    }
    return std::sqrt(std::max(0.0, dot(w, w)));
  };

  const std::size_t max_steps = std::min<std::size_t>(n - 1, 64);
  calx::random::Stream rng(0xF1ED1E2A9B3C5D71ULL,
                           static_cast<std::uint32_t>(n),
                           static_cast<std::uint32_t>(m_edges), 0);

  std::vector<std::vector<double>> Q;
  Q.reserve(max_steps);
  std::vector<double> alpha;
  std::vector<double> beta;
  alpha.reserve(max_steps);
  beta.reserve(max_steps);

  std::vector<double> q0(n, 0.0);
  for (std::size_t i = 0; i < n; ++i) q0[i] = rng.normal();
  double nrm0 = ortho_and_norm(q0, Q);
  if (nrm0 < 1e-12) {
    q0.assign(n, 0.0);
    q0[0] = 1.0;
    q0[1] = -1.0;
    nrm0 = ortho_and_norm(q0, Q);
  }
  if (nrm0 < 1e-12) return {0.0, std::vector<double>(n, 0.0)};
  for (double& v : q0) v /= nrm0;
  Q.push_back(std::move(q0));

  std::vector<double> w(n, 0.0);
  for (std::size_t k = 0; k < max_steps; ++k) {
    apply_L(Q[k], w);
    const double ak = dot(Q[k], w);
    alpha.push_back(ak);
    for (std::size_t i = 0; i < n; ++i) {
      w[i] -= ak * Q[k][i];
      if (k > 0) w[i] -= beta[k - 1] * Q[k - 1][i];
    }
    const double bk = ortho_and_norm(w, Q);
    if (k + 1 == max_steps) break;
    if (bk < 1e-11) {
      // Restart orthogonal direction in case of invariant eigenspace.
      std::vector<double> qr(n, 0.0);
      for (std::size_t i = 0; i < n; ++i) qr[i] = rng.normal();
      const double nr = ortho_and_norm(qr, Q);
      if (nr < 1e-11) break;
      for (double& v : qr) v /= nr;
      beta.push_back(0.0);
      Q.push_back(std::move(qr));
    } else {
      beta.push_back(bk);
      for (double& v : w) v /= bk;
      Q.push_back(w);
    }
  }

  const std::size_t s = alpha.size();
  std::vector<std::vector<double>> T(s, std::vector<double>(s, 0.0));
  for (std::size_t i = 0; i < s; ++i) {
    T[i][i] = alpha[i];
    if (i + 1 < s && i < beta.size()) {
      T[i][i + 1] = beta[i];
      T[i + 1][i] = beta[i];
    }
  }
  std::vector<std::vector<double>> Tvecs;
  const auto vals = symmetric_jacobi_eigenvalues(
      std::move(T), need_vector ? &Tvecs : nullptr);
  const double l2 = vals.empty() ? 0.0 : std::clamp(vals[0], 0.0, 2.0);
  std::vector<double> fvec(n, 0.0);
  if (need_vector && !vals.empty()) {
    for (std::size_t k = 0; k < s; ++k) {
      const double coeff = Tvecs[k][0];
      for (std::size_t i = 0; i < n; ++i) fvec[i] += coeff * Q[k][i];
    }
  }
  return {l2, std::move(fvec)};
}

// Evaluates exact Schneider R = (1/N) * sum_{q=1}^{N} |LCC(G \ {v_1..v_q})|/N
// given a removal sequence `rem_order` (permutation of 0..N-1) via reverse Union-Find.
inline double schneider_r_for_order(const TypedGraph& g,
                                    const std::vector<std::size_t>& rem_order) {
  const std::size_t n = g.node_count();
  if (n <= 1 || rem_order.size() != n) return 0.0;
  DisjointSet dsu(n);
  std::vector<std::uint8_t> active(n, 0);
  std::size_t max_comp = 0;
  double sum_s = 0.0;
  // Re-add from back: after activating rem_order[idx], the active set is
  // rem_order[idx..n-1], which equals removing the first q = idx nodes.
  for (std::size_t rev = n; rev > 1; --rev) {
    const std::size_t idx = rev - 1;
    const std::size_t u = rem_order[idx];
    active[u] = 1;
    if (max_comp < 1) max_comp = 1;
    for (const auto& [v, eidx] : g.adj[u]) {
      (void)eidx;
      if (active[v]) {
        const std::size_t sz = dsu.unite(u, v);
        if (sz > max_comp) max_comp = sz;
      }
    }
    // This corresponds to q = idx in {1, ..., n-1}; for q = n, LCC is 0.
    sum_s += static_cast<double>(max_comp) / static_cast<double>(n);
  }
  return sum_s / static_cast<double>(n);
}

// Tarjan linear-time bridge detection on an arbitrary subset or whole TypedGraph.
// Returns boolean flags `is_bridge[edge_idx]` for each edge in `g`.
inline std::vector<std::uint8_t> find_bridges(const TypedGraph& g) {
  const std::size_t n = g.node_count();
  const std::size_t m = g.edge_count();
  std::vector<std::uint8_t> is_bridge(m, 0);
  std::vector<std::size_t> disc(n, 0);
  std::vector<std::size_t> low(n, 0);
  std::size_t timer = 0;

  struct Frame {
    std::size_t u;
    std::size_t parent_edge;
    std::size_t iter;
  };
  constexpr std::size_t kNoEdge = std::numeric_limits<std::size_t>::max();
  std::vector<Frame> st;
  st.reserve(n);

  for (std::size_t root = 0; root < n; ++root) {
    if (disc[root] != 0) continue;
    disc[root] = low[root] = ++timer;
    st.push_back(Frame{root, kNoEdge, 0});
    while (!st.empty()) {
      Frame& fr = st.back();
      if (fr.iter < g.adj[fr.u].size()) {
        const auto [v, eidx] = g.adj[fr.u][fr.iter++];
        if (eidx == fr.parent_edge) continue;
        if (disc[v] == 0) {
          disc[v] = low[v] = ++timer;
          st.push_back(Frame{v, eidx, 0});
        } else {
          low[fr.u] = std::min(low[fr.u], disc[v]);
        }
      } else {
        const std::size_t u = fr.u;
        const std::size_t pe = fr.parent_edge;
        st.pop_back();
        if (!st.empty()) {
          const std::size_t p = st.back().u;
          low[p] = std::min(low[p], low[u]);
          if (low[u] > disc[p]) {
            is_bridge[pe] = 1;
          }
        }
      }
    }
  }
  return is_bridge;
}

}  // namespace detail

// Algebraic connectivity lambda_2 (Fiedler value of normalized Laplacian on LCC).
inline double algebraic_connectivity_l2(const TypedGraph& g) {
  const auto comps = g.connected_components();
  if (comps.empty() || comps[0].size() < 2) return 0.0;
  const auto& lcc = comps[0];
  const std::size_t k = lcc.size();
  std::vector<std::size_t> g2l(g.node_count(), std::numeric_limits<std::size_t>::max());
  for (std::size_t i = 0; i < k; ++i) g2l[lcc[i]] = i;
  std::vector<std::vector<std::size_t>> ladj(k);
  for (std::size_t i = 0; i < k; ++i) {
    for (const auto& [v, eidx] : g.adj[lcc[i]]) {
      (void)eidx;
      if (g2l[v] != std::numeric_limits<std::size_t>::max()) {
        ladj[i].push_back(g2l[v]);
      }
    }
  }
  return detail::normalized_fiedler_on_component(ladj, false).first;
}

// High-Degree Adaptive (HDA) targeted attack Schneider R-index (Schneider et al. 2011).
inline double schneider_r_targeted(const TypedGraph& g) {
  const std::size_t n = g.node_count();
  if (n <= 1) return 0.0;
  std::vector<std::size_t> cur_deg(n, 0);
  std::vector<std::uint8_t> alive(n, 1);
  // Max-heap ordered by (cur_deg, reverse node id so smallest id breaks ties deterministically).
  using Entry = std::pair<std::size_t, std::size_t>;
  auto cmp = [](const Entry& a, const Entry& b) {
    if (a.first != b.first) return a.first < b.first;
    return a.second > b.second;
  };
  std::priority_queue<Entry, std::vector<Entry>, decltype(cmp)> pq(cmp);
  for (std::size_t i = 0; i < n; ++i) {
    cur_deg[i] = g.adj[i].size();
    pq.push({cur_deg[i], i});
  }
  std::vector<std::size_t> order;
  order.reserve(n);
  while (!pq.empty() && order.size() < n) {
    const auto [d, u] = pq.top();
    pq.pop();
    if (!alive[u] || cur_deg[u] != d) continue;
    alive[u] = 0;
    order.push_back(u);
    for (const auto& [v, eidx] : g.adj[u]) {
      (void)eidx;
      if (alive[v] && cur_deg[v] > 0) {
        --cur_deg[v];
        pq.push({cur_deg[v], v});
      }
    }
  }
  return detail::schneider_r_for_order(g, order);
}

// Random node attack Schneider R-index averaged over deterministic trials.
inline double schneider_r_random(const TypedGraph& g,
                                 std::uint64_t seed = 0x5C4E1DE2ULL,
                                 std::size_t n_trials = 16) {
  const std::size_t n = g.node_count();
  if (n <= 1 || n_trials == 0) return 0.0;
  calx::random::Stream rng(seed, 0x52414E44u, static_cast<std::uint32_t>(n), 0);
  std::vector<std::size_t> perm(n);
  std::iota(perm.begin(), perm.end(), static_cast<std::size_t>(0));
  double total = 0.0;
  for (std::size_t t = 0; t < n_trials; ++t) {
    for (std::size_t i = n - 1; i > 0; --i) {
      const std::size_t j = static_cast<std::size_t>(rng.below(i + 1));
      std::swap(perm[i], perm[j]);
    }
    total += detail::schneider_r_for_order(g, perm);
  }
  return total / static_cast<double>(n_trials);
}

struct PercolationThresholds {
  double site_pc = 1.0;
  double bond_pc = 1.0;
};

// Fast Newman-Ziff Union-Find Monte Carlo site and bond percolation thresholds p_c.
// Lower p_c indicates earlier giant-component emergence (higher damage tolerance 1 - p_c).
inline PercolationThresholds percolation_thresholds(const TypedGraph& g,
                                                    std::uint64_t seed = 0x9E2C01A7ULL,
                                                    std::size_t n_trials = 24) {
  PercolationThresholds out{};
  const std::size_t n = g.node_count();
  const std::size_t m = g.edge_count();
  if (n <= 1 || m == 0 || n_trials == 0) return out;
  const std::size_t lcc0 = g.largest_component_size();
  if (lcc0 <= 1) return out;
  const std::size_t target_half = std::max<std::size_t>(2, (lcc0 + 1) / 2);

  calx::random::Stream rng(seed, 0x9E2C0001u,
                           static_cast<std::uint32_t>(n),
                           static_cast<std::uint32_t>(m));

  // Site percolation (Newman-Ziff node insertion).
  std::vector<std::size_t> nperm(n);
  std::iota(nperm.begin(), nperm.end(), static_cast<std::size_t>(0));
  std::vector<std::uint8_t> active(n, 0);
  detail::DisjointSet dsu(n);
  double site_sum = 0.0;

  for (std::size_t t = 0; t < n_trials; ++t) {
    for (std::size_t i = n - 1; i > 0; --i) {
      const std::size_t j = static_cast<std::size_t>(rng.below(i + 1));
      std::swap(nperm[i], nperm[j]);
    }
    dsu.reset(n);
    std::fill(active.begin(), active.end(), static_cast<std::uint8_t>(0));
    std::size_t max_c = 0;
    std::size_t crossed = n;
    for (std::size_t k = 0; k < n; ++k) {
      const std::size_t u = nperm[k];
      active[u] = 1;
      if (max_c < 1) max_c = 1;
      for (const auto& [v, eidx] : g.adj[u]) {
        (void)eidx;
        if (active[v]) {
          const std::size_t sz = dsu.unite(u, v);
          if (sz > max_c) max_c = sz;
        }
      }
      if (max_c >= target_half) {
        crossed = k + 1;
        break;
      }
    }
    site_sum += static_cast<double>(crossed) / static_cast<double>(n);
  }
  out.site_pc = std::clamp(site_sum / static_cast<double>(n_trials), 0.0, 1.0);

  // Bond percolation (Newman-Ziff edge insertion).
  std::vector<std::size_t> eperm(m);
  std::iota(eperm.begin(), eperm.end(), static_cast<std::size_t>(0));
  double bond_sum = 0.0;
  for (std::size_t t = 0; t < n_trials; ++t) {
    for (std::size_t i = m - 1; i > 0; --i) {
      const std::size_t j = static_cast<std::size_t>(rng.below(i + 1));
      std::swap(eperm[i], eperm[j]);
    }
    dsu.reset(n);
    std::size_t max_c = 1;
    std::size_t crossed = m;
    for (std::size_t k = 0; k < m; ++k) {
      const TypedEdge& e = g.edges[eperm[k]];
      const std::size_t sz = dsu.unite(e.u, e.v);
      if (sz > max_c) max_c = sz;
      if (max_c >= target_half) {
        crossed = k + 1;
        break;
      }
    }
    bond_sum += static_cast<double>(crossed) / static_cast<double>(m);
  }
  out.bond_pc = std::clamp(bond_sum / static_cast<double>(n_trials), 0.0, 1.0);
  return out;
}

// Buldyrev two-layer Giant Mutually Connected Component (GMCC) survival under shock.
// Couples Layer A (MobilityAndInterface + LifelineAndMetabolicInfrastructure)
// with Layer B (BuiltShelterAndActivity + SocialAndCivicCommons + EcologicalAndBlueGreenCommons).
inline double gmcc_survival_once(const TypedGraph& g,
                                 const std::vector<std::uint8_t>& initially_alive) {
  const std::size_t n = g.node_count();
  if (n == 0 || initially_alive.size() != n) return 0.0;

  std::vector<std::uint8_t> in_a(n, 0);
  std::vector<std::uint8_t> in_b(n, 0);
  std::size_t count_a0 = 0;
  std::size_t count_b0 = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (TypeLattice::is_layer_a(g.nodes[i].type)) {
      in_a[i] = 1;
      ++count_a0;
    } else if (TypeLattice::is_layer_b(g.nodes[i].type)) {
      in_b[i] = 1;
      ++count_b0;
    }
  }

  // Helper: restrict active set within a layer to its largest intra-layer connected component.
  auto restrict_to_lcc = [&](std::vector<std::uint8_t>& active,
                             const std::vector<std::uint8_t>& mask,
                             bool require_intra) -> bool {
    std::vector<std::uint8_t> vis(n, 0);
    std::vector<std::size_t> best;
    std::vector<std::size_t> cur;
    for (std::size_t i = 0; i < n; ++i) {
      if (!active[i] || !mask[i] || vis[i]) continue;
      cur.clear();
      vis[i] = 1;
      cur.push_back(i);
      std::size_t head = 0;
      while (head < cur.size()) {
        const std::size_t u = cur[head++];
        for (const auto& [v, eidx] : g.adj[u]) {
          (void)eidx;
          if (!active[v] || vis[v]) continue;
          if (require_intra && !mask[v]) continue;
          vis[v] = 1;
          cur.push_back(v);
        }
      }
      if (cur.size() > best.size()) best = cur;
    }
    bool changed = false;
    std::vector<std::uint8_t> keep(n, 0);
    for (std::size_t u : best) keep[u] = 1;
    for (std::size_t i = 0; i < n; ++i) {
      if (mask[i] && active[i] && !keep[i]) {
        active[i] = 0;
        changed = true;
      }
    }
    return changed;
  };

  // Fallback for single-layer graphs.
  if (count_a0 == 0 || count_b0 == 0) {
    std::vector<std::uint8_t> alive = initially_alive;
    std::vector<std::uint8_t> all(n, 1);
    restrict_to_lcc(alive, all, false);
    std::size_t surv = 0;
    for (std::uint8_t x : alive) surv += x;
    return static_cast<double>(surv) / static_cast<double>(n);
  }

  bool has_intra_a = false;
  bool has_intra_b = false;
  std::vector<std::uint8_t> a_had_b_dep(n, 0);
  std::vector<std::uint8_t> b_had_a_dep(n, 0);
  for (const auto& e : g.edges) {
    if (in_a[e.u] && in_a[e.v]) has_intra_a = true;
    if (in_b[e.u] && in_b[e.v]) has_intra_b = true;
    if (in_a[e.u] && in_b[e.v]) {
      a_had_b_dep[e.u] = 1;
      b_had_a_dep[e.v] = 1;
    }
    if (in_b[e.u] && in_a[e.v]) {
      b_had_a_dep[e.u] = 1;
      a_had_b_dep[e.v] = 1;
    }
  }

  std::vector<std::uint8_t> alive = initially_alive;
  for (std::size_t iter = 0; iter < n + 2; ++iter) {
    bool changed = false;
    if (has_intra_a) {
      if (restrict_to_lcc(alive, in_a, true)) changed = true;
    }
    if (has_intra_b) {
      if (restrict_to_lcc(alive, in_b, true)) changed = true;
    }
    // Cross-layer mutual interdependence pruning (Buldyrev 2010 / Shao 2011).
    for (std::size_t i = 0; i < n; ++i) {
      if (!alive[i]) continue;
      if (in_b[i]) {
        bool has_support = false;
        for (const auto& [v, eidx] : g.adj[i]) {
          (void)eidx;
          if (alive[v] && in_a[v]) {
            has_support = true;
            break;
          }
        }
        if (!has_support) {
          alive[i] = 0;
          changed = true;
        }
      } else if (in_a[i] && a_had_b_dep[i]) {
        bool serves_b = false;
        for (const auto& [v, eidx] : g.adj[i]) {
          (void)eidx;
          if (alive[v] && in_b[v]) {
            serves_b = true;
            break;
          }
        }
        if (!serves_b) {
          alive[i] = 0;
          changed = true;
        }
      }
    }
    if (!changed) break;
  }

  std::size_t surviving = 0;
  for (std::size_t i = 0; i < n; ++i) {
    if (alive[i] && (in_a[i] || in_b[i])) ++surviving;
  }
  const std::size_t denom = count_a0 + count_b0;
  return denom > 0 ? static_cast<double>(surviving) / static_cast<double>(denom) : 0.0;
}

inline double gmcc_survival(const TypedGraph& g,
                            double shock_fraction = 0.20,
                            bool targeted = false,
                            std::uint64_t seed = 0xB01D7E0FULL,
                            std::size_t n_trials = 16) {
  const std::size_t n = g.node_count();
  if (n == 0) return 0.0;
  const double f = std::clamp(detail::sanitize_finite(shock_fraction, 0.20), 0.0, 1.0);
  const std::size_t n_remove = static_cast<std::size_t>(std::floor(f * static_cast<double>(n) + 1e-12));

  if (targeted) {
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), static_cast<std::size_t>(0));
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
      if (g.adj[a].size() != g.adj[b].size()) return g.adj[a].size() > g.adj[b].size();
      return a < b;
    });
    std::vector<std::uint8_t> alive(n, 1);
    for (std::size_t i = 0; i < std::min(n_remove, n); ++i) alive[order[i]] = 0;
    return gmcc_survival_once(g, alive);
  }

  if (n_trials == 0) return 0.0;
  calx::random::Stream rng(seed, 0x6D636301u, static_cast<std::uint32_t>(n), 0);
  std::vector<std::size_t> perm(n);
  std::iota(perm.begin(), perm.end(), static_cast<std::size_t>(0));
  double sum = 0.0;
  for (std::size_t t = 0; t < n_trials; ++t) {
    for (std::size_t i = n - 1; i > 0; --i) {
      const std::size_t j = static_cast<std::size_t>(rng.below(i + 1));
      std::swap(perm[i], perm[j]);
    }
    std::vector<std::uint8_t> alive(n, 1);
    for (std::size_t i = 0; i < std::min(n_remove, n); ++i) alive[perm[i]] = 0;
    sum += gmcc_survival_once(g, alive);
  }
  return sum / static_cast<double>(n_trials);
}

// Fraction of BuiltShelterAndActivity nodes still reaching a Lifeline or CivicCommons
// node after hazard removal (default 15% random edge + node hazard).
inline double lifeline_reachability_under_shock(const TypedGraph& g,
                                                double hazard_fraction = 0.15,
                                                std::uint64_t seed = 0x11FE114EULL,
                                                std::size_t n_trials = 16) {
  const std::size_t n = g.node_count();
  const std::size_t m = g.edge_count();
  if (n == 0 || n_trials == 0) return 0.0;

  std::vector<std::size_t> shelters;
  std::vector<std::size_t> services;
  for (std::size_t i = 0; i < n; ++i) {
    if (TypeLattice::is_shelter(g.nodes[i].type)) shelters.push_back(i);
    if (TypeLattice::is_lifeline_or_civic(g.nodes[i].type)) services.push_back(i);
  }
  if (services.empty()) return 0.0;
  if (shelters.empty()) {
    for (std::size_t i = 0; i < n; ++i) {
      if (!TypeLattice::is_lifeline_or_civic(g.nodes[i].type)) shelters.push_back(i);
    }
  }
  if (shelters.empty()) return 1.0;

  const double hf = std::clamp(detail::sanitize_finite(hazard_fraction, 0.15), 0.0, 1.0);
  const std::size_t rem_edges = static_cast<std::size_t>(std::floor(hf * static_cast<double>(m) + 1e-12));
  const std::size_t rem_nodes = static_cast<std::size_t>(std::floor(0.5 * hf * static_cast<double>(n) + 1e-12));

  calx::random::Stream rng(seed, 0x11FE0001u,
                           static_cast<std::uint32_t>(n),
                           static_cast<std::uint32_t>(m));
  std::vector<std::size_t> eperm(m);
  std::iota(eperm.begin(), eperm.end(), static_cast<std::size_t>(0));
  std::vector<std::size_t> nperm(n);
  std::iota(nperm.begin(), nperm.end(), static_cast<std::size_t>(0));

  std::vector<std::uint8_t> edge_alive(m, 1);
  std::vector<std::uint8_t> node_alive(n, 1);
  std::vector<std::uint8_t> reached(n, 0);
  std::vector<std::size_t> q;
  q.reserve(n);

  double total_frac = 0.0;
  for (std::size_t t = 0; t < n_trials; ++t) {
    std::fill(edge_alive.begin(), edge_alive.end(), static_cast<std::uint8_t>(1));
    std::fill(node_alive.begin(), node_alive.end(), static_cast<std::uint8_t>(1));
    std::fill(reached.begin(), reached.end(), static_cast<std::uint8_t>(0));

    if (m > 0 && rem_edges > 0) {
      for (std::size_t i = m - 1; i > 0; --i) {
        const std::size_t j = static_cast<std::size_t>(rng.below(i + 1));
        std::swap(eperm[i], eperm[j]);
      }
      for (std::size_t k = 0; k < std::min(rem_edges, m); ++k) {
        edge_alive[eperm[k]] = 0;
      }
    }
    if (n > 0 && rem_nodes > 0) {
      for (std::size_t i = n - 1; i > 0; --i) {
        const std::size_t j = static_cast<std::size_t>(rng.below(i + 1));
        std::swap(nperm[i], nperm[j]);
      }
      for (std::size_t k = 0; k < std::min(rem_nodes, n); ++k) {
        node_alive[nperm[k]] = 0;
      }
    }

    q.clear();
    for (std::size_t s : services) {
      if (node_alive[s]) {
        reached[s] = 1;
        q.push_back(s);
      }
    }
    std::size_t head = 0;
    while (head < q.size()) {
      const std::size_t u = q[head++];
      for (const auto& [v, eidx] : g.adj[u]) {
        if (edge_alive[eidx] && node_alive[v] && !reached[v]) {
          reached[v] = 1;
          q.push_back(v);
        }
      }
    }

    std::size_t ok = 0;
    for (std::size_t sh : shelters) {
      if (node_alive[sh] && reached[sh]) ++ok;
    }
    total_frac += static_cast<double>(ok) / static_cast<double>(shelters.size());
  }
  return total_frac / static_cast<double>(n_trials);
}

// ============================================================================
// 4. Typed Probabilistic Hyperedge-Replacement Graph Grammar (TypedHRG)
// ============================================================================

struct Nonterminal {
  std::uint32_t id = 0;
  std::size_t rank = 0;
  std::vector<std::uint16_t> port_types;      // canonical sorted projected port codes
  std::vector<NodeType> port_node_types;      // canonical sorted projected NodeTypes
  std::uint32_t interface_id = 0;             // canonical interface cluster ID
};

struct HRGInternalNode {
  double dx = 0.0;
  double dy = 0.0;
  NodeType type{};
  NodeAttributes attr{};
};

struct HRGEdge {
  std::size_t u = 0;  // local index in [0, external_ports.size() + internal_nodes.size())
  std::size_t v = 0;
  EdgeKind kind = EdgeKind::StreetConnectivity;
  double weight = 1.0;
};

struct HRGChildHyperedge {
  std::uint32_t nonterminal_id = 0;
  std::vector<std::size_t> attachment_ports;  // local indices in [0, k + m)
};

struct HRGRule {
  std::uint32_t id = 0;
  std::uint32_t lhs_nonterminal = 0;
  std::size_t boundary_rank = 0;
  std::vector<std::size_t> external_ports;    // 0 .. boundary_rank - 1
  std::vector<HRGInternalNode> internal_nodes;
  std::vector<HRGEdge> terminal_edges;
  std::vector<HRGChildHyperedge> child_hyperedges;

  // Chi-Geman MLE statistics & MDL encoding length.
  std::size_t count = 0;
  double probability = 0.0;
  double rule_mdl_bits = 0.0;

  // Structural & urban resilience motif tags.
  bool has_cross_type_triad = false;
  bool has_positive_ricci_bridge = false;
  bool is_dendritic_cut_rule = false;
  bool has_lifeline_redundancy = false;

  // Canonical structural signature string (for exact cross-city prequential matching).
  std::string canonical_key;
};

struct TypedHRG {
  int level = 1;
  std::uint32_t axiom_nonterminal = 0;
  std::size_t source_node_count = 0;
  std::size_t source_edge_count = 0;
  std::size_t type_vocab_size = TypeLattice::kLevel1Count;
  std::vector<Nonterminal> nonterminals;
  std::vector<HRGRule> rules;
  std::vector<std::vector<std::uint32_t>> rules_by_nt;
};

constexpr std::size_t kNoStep = std::numeric_limits<std::size_t>::max();

struct DerivationStep {
  std::size_t step_id = 0;
  std::size_t parent_step = kNoStep;
  std::size_t depth = 0;
  std::uint32_t nonterminal_id = 0;
  std::uint32_t rule_id = 0;
  std::vector<std::size_t> child_steps;
  // Original node IDs created by this rule's internal_nodes (in canonical slot order).
  // Used strictly to report the exact vertex bijection for lossless replay verification.
  std::vector<std::size_t> orig_internal_ids;
  // Exact original coordinates and uncoarsened node types for exact geometric reconstruction.
  std::vector<TypedNode> orig_internal_nodes;
};

struct DerivationTree {
  std::size_t root_step = 0;
  std::vector<DerivationStep> steps;
};

struct InductionOptions {
  int level = 1;                 // Granularity level in {1, 2, 3}
  std::size_t max_leaf_size = 5; // Stop partitioning when cluster size <= max_leaf_size
  bool exact_edge_weights = false;
};

struct TypedHRGResult {
  TypedHRG grammar{};
  DerivationTree derivation{};
  // Exact edge-level provenance counts for inter-cluster positive-Ricci bridge density.
  std::size_t inter_cluster_edges = 0;
  std::size_t positive_ricci_inter_cluster_edges = 0;
};

namespace detail {

// Koenig's theorem exact minimum vertex cover on a bipartite graph (A_cut, B_cut).
// Returns (cover_in_A_indices, cover_in_B_indices) covering every edge of adj_ab.
inline std::pair<std::vector<std::size_t>, std::vector<std::size_t>>
bipartite_min_vertex_cover(std::size_t na,
                           std::size_t nb,
                           const std::vector<std::vector<std::size_t>>& adj_ab) {
  constexpr std::size_t kNone = std::numeric_limits<std::size_t>::max();
  std::vector<std::size_t> match_a(na, kNone);
  std::vector<std::size_t> match_b(nb, kNone);
  std::vector<std::uint8_t> vis_b(nb, 0);

  // Greedy initial matching for speed.
  for (std::size_t u = 0; u < na; ++u) {
    for (std::size_t v : adj_ab[u]) {
      if (match_b[v] == kNone) {
        match_a[u] = v;
        match_b[v] = u;
        break;
      }
    }
  }

  // Kuhn augmenting-path DFS.
  auto augment = [&](auto&& self, std::size_t u) -> bool {
    for (std::size_t v : adj_ab[u]) {
      if (vis_b[v]) continue;
      vis_b[v] = 1;
      if (match_b[v] == kNone || self(self, match_b[v])) {
        match_a[u] = v;
        match_b[v] = u;
        return true;
      }
    }
    return false;
  };
  for (std::size_t u = 0; u < na; ++u) {
    if (match_a[u] == kNone) {
      std::fill(vis_b.begin(), vis_b.end(), static_cast<std::uint8_t>(0));
      augment(augment, u);
    }
  }

  // Koenig alternating BFS from unmatched vertices in A.
  std::vector<std::uint8_t> reach_a(na, 0);
  std::vector<std::uint8_t> reach_b(nb, 0);
  std::vector<std::size_t> q;
  for (std::size_t u = 0; u < na; ++u) {
    if (match_a[u] == kNone) {
      reach_a[u] = 1;
      q.push_back(u);
    }
  }
  std::size_t head = 0;
  while (head < q.size()) {
    const std::size_t u = q[head++];
    for (std::size_t v : adj_ab[u]) {
      if (!reach_b[v] && match_a[u] != v) {
        reach_b[v] = 1;
        if (match_b[v] != kNone && !reach_a[match_b[v]]) {
          reach_a[match_b[v]] = 1;
          q.push_back(match_b[v]);
        }
      }
    }
  }

  std::vector<std::size_t> cover_a;
  std::vector<std::size_t> cover_b;
  for (std::size_t u = 0; u < na; ++u) {
    if (!reach_a[u]) cover_a.push_back(u);
  }
  for (std::size_t v = 0; v < nb; ++v) {
    if (reach_b[v]) cover_b.push_back(v);
  }
  return {std::move(cover_a), std::move(cover_b)};
}

struct Bisection {
  std::vector<std::size_t> left;
  std::vector<std::size_t> right;
  std::vector<std::size_t> separator;
};

// Deterministic balanced subgraph bisector + Koenig minimum vertex separator.
inline Bisection bisect_with_min_separator(const TypedGraph& g,
                                           const std::vector<std::size_t>& subset) {
  const std::size_t k = subset.size();
  Bisection best{};
  if (k <= 1) {
    best.separator = subset;
    return best;
  }

  std::vector<std::size_t> g2l(g.node_count(), std::numeric_limits<std::size_t>::max());
  for (std::size_t i = 0; i < k; ++i) g2l[subset[i]] = i;

  std::vector<std::vector<std::size_t>> ladj(k);
  for (std::size_t i = 0; i < k; ++i) {
    for (const auto& [v, eidx] : g.adj[subset[i]]) {
      (void)eidx;
      if (g2l[v] != std::numeric_limits<std::size_t>::max()) {
        ladj[i].push_back(g2l[v]);
      }
    }
  }

  // 1. Check disconnected components first (0-separator split!).
  std::vector<std::uint8_t> vis(k, 0);
  std::vector<std::vector<std::size_t>> comps;
  std::vector<std::size_t> q;
  for (std::size_t i = 0; i < k; ++i) {
    if (vis[i]) continue;
    q.clear();
    vis[i] = 1;
    q.push_back(i);
    std::size_t head = 0;
    while (head < q.size()) {
      const std::size_t u = q[head++];
      for (std::size_t v : ladj[u]) {
        if (!vis[v]) {
          vis[v] = 1;
          q.push_back(v);
        }
      }
    }
    comps.push_back(q);
  }

  if (comps.size() >= 2) {
    std::sort(comps.begin(), comps.end(),
              [](const auto& a, const auto& b) { return a.size() > b.size(); });
    for (const auto& c : comps) {
      if (best.left.size() <= best.right.size()) {
        for (std::size_t li : c) best.left.push_back(subset[li]);
      } else {
        for (std::size_t li : c) best.right.push_back(subset[li]);
      }
    }
    return best;
  }

  // 2. Check for a balanced Tarjan bridge (exact 1-edge cut for trees / dendritic sprawl).
  {
    std::vector<std::size_t> disc(k, 0);
    std::vector<std::size_t> low(k, 0);
    std::vector<std::size_t> sub_sz(k, 1);
    std::vector<std::size_t> par(k, std::numeric_limits<std::size_t>::max());
    std::size_t timer = 0;
    std::size_t best_bridge_child = std::numeric_limits<std::size_t>::max();
    std::size_t best_balance = 0;
    const std::size_t min_side = std::max<std::size_t>(1, k / 5);

    auto dfs = [&](auto&& self, std::size_t u, std::size_t p) -> void {
      disc[u] = low[u] = ++timer;
      par[u] = p;
      sub_sz[u] = 1;
      for (std::size_t v : ladj[u]) {
        if (v == p) continue;
        if (disc[v] == 0) {
          self(self, v, u);
          sub_sz[u] += sub_sz[v];
          low[u] = std::min(low[u], low[v]);
          if (low[v] > disc[u]) {
            const std::size_t bal = std::min(sub_sz[v], k - sub_sz[v]);
            if (bal >= min_side && bal > best_balance) {
              best_balance = bal;
              best_bridge_child = v;
            }
          }
        } else {
          low[u] = std::min(low[u], disc[v]);
        }
      }
    };
    dfs(dfs, 0, std::numeric_limits<std::size_t>::max());

    if (best_bridge_child != std::numeric_limits<std::size_t>::max()) {
      const std::size_t u_sep = par[best_bridge_child];
      std::vector<std::uint8_t> in_child(k, 0);
      q.clear();
      in_child[best_bridge_child] = 1;
      q.push_back(best_bridge_child);
      std::size_t head = 0;
      while (head < q.size()) {
        const std::size_t u = q[head++];
        for (std::size_t v : ladj[u]) {
          if (v == u_sep || in_child[v]) continue;
          in_child[v] = 1;
          q.push_back(v);
        }
      }
      best.separator.push_back(subset[u_sep]);
      for (std::size_t i = 0; i < k; ++i) {
        if (i == u_sep) continue;
        if (in_child[i]) best.left.push_back(subset[i]);
        else best.right.push_back(subset[i]);
      }
      return best;
    }
  }

  // Helper to evaluate a side assignment `side[i] in {0, 1}`, locally refine cut edges,
  // and compute its exact Koenig minimum vertex separator.
  auto eval_partition = [&](std::vector<std::uint8_t> side) -> std::tuple<std::size_t, std::size_t, std::size_t, Bisection> {
    // 1-pass deterministic Fiduccia-Mattheyses boundary swap refinement.
    std::size_t n0 = 0;
    for (std::uint8_t s : side) n0 += (s == 0);
    std::size_t n1 = k - n0;
    const std::size_t max_imbal = std::max<std::size_t>(2, k / 5);

    for (int pass = 0; pass < 3; ++pass) {
      bool improved = false;
      for (std::size_t u = 0; u < k; ++u) {
        int gain = 0;
        for (std::size_t v : ladj[u]) {
          gain += (side[v] != side[u]) ? 1 : -1;
        }
        if (gain > 0) {
          if (side[u] == 0 && n0 > 2 && (n1 + 1) <= n0 + max_imbal) {
            side[u] = 1;
            --n0;
            ++n1;
            improved = true;
          } else if (side[u] == 1 && n1 > 2 && (n0 + 1) <= n1 + max_imbal) {
            side[u] = 0;
            --n1;
            ++n0;
            improved = true;
          }
        }
      }
      if (!improved) break;
    }

    // Build crossing bipartite graph between A_cut (side 0) and B_cut (side 1).
    std::vector<std::size_t> a_idx(k, std::numeric_limits<std::size_t>::max());
    std::vector<std::size_t> b_idx(k, std::numeric_limits<std::size_t>::max());
    std::vector<std::size_t> a_nodes;
    std::vector<std::size_t> b_nodes;
    std::size_t cut_edges = 0;
    for (std::size_t u = 0; u < k; ++u) {
      if (side[u] != 0) continue;
      for (std::size_t v : ladj[u]) {
        if (side[v] == 1) {
          ++cut_edges;
          if (a_idx[u] == std::numeric_limits<std::size_t>::max()) {
            a_idx[u] = a_nodes.size();
            a_nodes.push_back(u);
          }
          if (b_idx[v] == std::numeric_limits<std::size_t>::max()) {
            b_idx[v] = b_nodes.size();
            b_nodes.push_back(v);
          }
        }
      }
    }
    std::vector<std::vector<std::size_t>> adj_ab(a_nodes.size());
    for (std::size_t i = 0; i < a_nodes.size(); ++i) {
      const std::size_t u = a_nodes[i];
      for (std::size_t v : ladj[u]) {
        if (side[v] == 1) adj_ab[i].push_back(b_idx[v]);
      }
    }
    const auto [cov_a, cov_b] = bipartite_min_vertex_cover(a_nodes.size(), b_nodes.size(), adj_ab);
    std::vector<std::uint8_t> in_sep(k, 0);
    for (std::size_t i : cov_a) in_sep[a_nodes[i]] = 1;
    for (std::size_t j : cov_b) in_sep[b_nodes[j]] = 1;

    Bisection res{};
    for (std::size_t i = 0; i < k; ++i) {
      if (in_sep[i]) res.separator.push_back(subset[i]);
      else if (side[i] == 0) res.left.push_back(subset[i]);
      else res.right.push_back(subset[i]);
    }
    const std::size_t imbal =
        res.left.size() > res.right.size() ? (res.left.size() - res.right.size())
                                           : (res.right.size() - res.left.size());
    return {res.separator.size(), cut_edges, imbal, std::move(res)};
  };

  auto side_from_scores = [&](const std::vector<double>& score) {
    std::vector<std::size_t> ord(k);
    std::iota(ord.begin(), ord.end(), static_cast<std::size_t>(0));
    std::sort(ord.begin(), ord.end(), [&](std::size_t a, std::size_t b) {
      if (std::fabs(score[a] - score[b]) > 1e-12) return score[a] < score[b];
      return subset[a] < subset[b];
    });
    std::vector<std::uint8_t> side(k, 1);
    for (std::size_t i = 0; i < k / 2; ++i) side[ord[i]] = 0;
    return side;
  };

  std::vector<std::vector<std::uint8_t>> candidates;

  // Candidate 1: Spatial principal-axis (2x2 covariance inertial bisection).
  {
    double mx = 0.0;
    double my = 0.0;
    for (std::size_t u : subset) {
      mx += g.nodes[u].x;
      my += g.nodes[u].y;
    }
    mx /= static_cast<double>(k);
    my /= static_cast<double>(k);
    double cxx = 0.0;
    double cxy = 0.0;
    double cyy = 0.0;
    for (std::size_t u : subset) {
      const double dx = g.nodes[u].x - mx;
      const double dy = g.nodes[u].y - my;
      cxx += dx * dx;
      cxy += dx * dy;
      cyy += dy * dy;
    }
    const double angle = 0.5 * std::atan2(2.0 * cxy, cxx - cyy);
    const double vx = std::cos(angle);
    const double vy = std::sin(angle);
    std::vector<double> proj(k, 0.0);
    for (std::size_t i = 0; i < k; ++i) {
      proj[i] = (g.nodes[subset[i]].x - mx) * vx + (g.nodes[subset[i]].y - my) * vy;
    }
    candidates.push_back(side_from_scores(proj));
  }

  // Candidate 2: Double-sweep BFS pseudo-peripheral bisection.
  {
    auto bfs_dist = [&](std::size_t src) {
      std::vector<std::size_t> dist(k, std::numeric_limits<std::size_t>::max());
      std::vector<std::size_t> bq;
      bq.reserve(k);
      dist[src] = 0;
      bq.push_back(src);
      std::size_t head = 0;
      while (head < bq.size()) {
        const std::size_t u = bq[head++];
        for (std::size_t v : ladj[u]) {
          if (dist[v] == std::numeric_limits<std::size_t>::max()) {
            dist[v] = dist[u] + 1;
            bq.push_back(v);
          }
        }
      }
      return std::pair<std::vector<std::size_t>, std::size_t>{std::move(dist), bq.back()};
    };
    const auto [d0, a] = bfs_dist(0);
    (void)d0;
    const auto [da, b] = bfs_dist(a);
    const auto [db, c] = bfs_dist(b);
    (void)c;
    std::vector<double> score(k, 0.0);
    for (std::size_t i = 0; i < k; ++i) {
      score[i] = static_cast<double>(da[i]) - static_cast<double>(db[i]);
    }
    candidates.push_back(side_from_scores(score));
  }

  // Candidate 3: Fiedler spectral bisection (for moderate clusters k <= 192).
  if (k <= 192) {
    const auto [l2, fvec] = normalized_fiedler_on_component(ladj, true);
    (void)l2;
    candidates.push_back(side_from_scores(fvec));
  }

  std::tuple<std::size_t, std::size_t, std::size_t> best_key{
      std::numeric_limits<std::size_t>::max(),
      std::numeric_limits<std::size_t>::max(),
      std::numeric_limits<std::size_t>::max()};

  for (auto& cand : candidates) {
    auto [sep_sz, cut_sz, imbal, bis] = eval_partition(std::move(cand));
    const auto key = std::make_tuple(sep_sz, cut_sz, imbal);
    if (key < best_key) {
      best_key = key;
      best = std::move(bis);
    }
  }
  return best;
}

struct RawNode {
  std::size_t step_id = 0;
  std::size_t parent = kNoStep;
  std::size_t depth = 0;
  std::vector<std::size_t> ext_orig;     // original node IDs of external ports
  std::vector<std::size_t> int_orig;     // original node IDs created here
  std::vector<HRGEdge> local_edges;      // local indices in [0, ext.size() + int.size())
  std::vector<std::size_t> orig_edge_ids;// matching original edge indices in g
  std::vector<std::size_t> child_steps;
  std::vector<std::vector<std::size_t>> child_att_local;
};

}  // namespace detail

// Exact lossless hierarchical Typed Probabilistic HRG induction.
inline TypedHRGResult induce_typed_hrg(const TypedGraph& g, InductionOptions opt = {}) {
  TypedHRGResult result{};
  const int level = std::clamp(opt.level, 1, 3);
  const std::size_t max_leaf = std::max<std::size_t>(1, opt.max_leaf_size);
  result.grammar.level = level;
  result.grammar.source_node_count = g.node_count();
  result.grammar.source_edge_count = g.edge_count();

  if (g.node_count() == 0) {
    Nonterminal ax{};
    ax.id = 0;
    ax.rank = 0;
    ax.interface_id = 0;
    result.grammar.nonterminals.push_back(ax);
    result.grammar.rules_by_nt.emplace_back();
    return result;
  }

  // Vocabulary size at target granularity level.
  std::set<NodeType> vocab;
  for (const auto& nd : g.nodes) vocab.insert(nd.type.project_to_level(level));
  result.grammar.type_vocab_size = std::max<std::size_t>(
      level == 1 ? TypeLattice::kLevel1Count : 2, vocab.size());

  // Precompute exact Forman-Ricci curvatures, triangles, and 2-edge-connectivity in G.
  const std::vector<double> ricci = all_forman_ricci(g);
  const std::vector<std::uint8_t> is_bridge = detail::find_bridges(g);
  std::vector<std::size_t> non_bridge_deg(g.node_count(), 0);
  for (std::size_t ei = 0; ei < g.edge_count(); ++ei) {
    if (!is_bridge[ei]) {
      ++non_bridge_deg[g.edges[ei].u];
      ++non_bridge_deg[g.edges[ei].v];
    }
  }
  // Check for each edge whether it participates in a cross-L1-family triangle in G.
  std::vector<std::uint8_t> edge_in_cross_tri(g.edge_count(), 0);
  for (std::size_t ei = 0; ei < g.edge_count(); ++ei) {
    const TypedEdge& e = g.edges[ei];
    const auto& au = g.adj[e.u];
    const auto& av = g.adj[e.v];
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < au.size() && j < av.size()) {
      if (au[i].first == av[j].first) {
        const std::size_t w = au[i].first;
        const std::uint8_t fu = g.nodes[e.u].type.l1;
        const std::uint8_t fv = g.nodes[e.v].type.l1;
        const std::uint8_t fw = g.nodes[w].type.l1;
        if (fu != fv || fu != fw || fv != fw) {
          edge_in_cross_tri[ei] = 1;
          break;
        }
        ++i;
        ++j;
      } else if (au[i].first < av[j].first) {
        ++i;
      } else {
        ++j;
      }
    }
  }

  // Step 1: Top-down recursive decomposition into raw tree nodes.
  std::vector<detail::RawNode> raw;
  std::vector<std::size_t> all_nodes(g.node_count());
  std::iota(all_nodes.begin(), all_nodes.end(), static_cast<std::size_t>(0));

  // Reusable lookup array for membership tests.
  std::vector<std::size_t> local_pos(g.node_count(), std::numeric_limits<std::size_t>::max());
  std::vector<std::uint8_t> in_sub(g.node_count(), 0);

  auto build = [&](auto&& self,
                   std::size_t parent_id,
                   std::size_t depth,
                   std::vector<std::size_t> ext_orig,
                   std::vector<std::size_t> int_pool) -> std::size_t {
    const std::size_t sid = raw.size();
    raw.emplace_back();
    raw[sid].step_id = sid;
    raw[sid].parent = parent_id;
    raw[sid].depth = depth;
    raw[sid].ext_orig = std::move(ext_orig);

    std::vector<std::size_t> created_here;
    std::vector<std::vector<std::size_t>> child_pools;

    if (int_pool.size() <= max_leaf) {
      created_here = std::move(int_pool);
    } else {
      detail::Bisection bis = detail::bisect_with_min_separator(g, int_pool);
      if (bis.left.empty() && bis.right.empty()) {
        created_here = std::move(int_pool);
      } else {
        created_here = std::move(bis.separator);
        if (!bis.left.empty()) child_pools.push_back(std::move(bis.left));
        if (!bis.right.empty()) child_pools.push_back(std::move(bis.right));
      }
    }

    raw[sid].int_orig = created_here;
    const std::size_t k = raw[sid].ext_orig.size();
    const std::size_t m = raw[sid].int_orig.size();

    for (std::size_t i = 0; i < k; ++i) local_pos[raw[sid].ext_orig[i]] = i;
    for (std::size_t j = 0; j < m; ++j) local_pos[raw[sid].int_orig[j]] = k + j;

    // Collect every edge incident to created_here whose other endpoint is in ext_orig U created_here.
    // Every edge in G has one endpoint created at an ancestor (or same step) of the other, so
    // each edge is assigned to EXACTLY one derivation step.
    for (std::size_t j = 0; j < m; ++j) {
      const std::size_t u = raw[sid].int_orig[j];
      const std::size_t lu = k + j;
      for (const auto& [v, eidx] : g.adj[u]) {
        const std::size_t lv = local_pos[v];
        if (lv == std::numeric_limits<std::size_t>::max()) continue;
        // Avoid double-counting edges strictly within created_here.
        if (lv >= k && lu > lv) continue;
        const std::size_t a = std::min(lu, lv);
        const std::size_t b = std::max(lu, lv);
        raw[sid].local_edges.push_back(
            HRGEdge{a, b, g.edges[eidx].kind, g.edges[eidx].weight});
        raw[sid].orig_edge_ids.push_back(eidx);
        // Track inter-cluster bridge edges (connecting external port to newly created node,
        // or connecting separator nodes across sub-clusters).
        if (a < k || !child_pools.empty()) {
          ++result.inter_cluster_edges;
          if (ricci[eidx] > 0.0) ++result.positive_ricci_inter_cluster_edges;
        }
      }
    }

    // Compute exact active boundary ports for each child pool before clearing local_pos.
    std::vector<std::vector<std::size_t>> child_ext_origs;
    std::vector<std::vector<std::size_t>> child_att_locals;
    child_ext_origs.reserve(child_pools.size());
    child_att_locals.reserve(child_pools.size());

    for (const auto& pool : child_pools) {
      for (std::size_t u : pool) in_sub[u] = 1;
      std::vector<std::size_t> c_ext;
      std::vector<std::size_t> c_att;
      // Check external ports and created_here for edges into `pool`.
      for (std::size_t i = 0; i < k; ++i) {
        const std::size_t pnode = raw[sid].ext_orig[i];
        for (const auto& [v, eidx] : g.adj[pnode]) {
          (void)eidx;
          if (in_sub[v]) {
            c_ext.push_back(pnode);
            c_att.push_back(i);
            break;
          }
        }
      }
      for (std::size_t j = 0; j < m; ++j) {
        const std::size_t mnode = raw[sid].int_orig[j];
        for (const auto& [v, eidx] : g.adj[mnode]) {
          (void)eidx;
          if (in_sub[v]) {
            c_ext.push_back(mnode);
            c_att.push_back(k + j);
            break;
          }
        }
      }
      for (std::size_t u : pool) in_sub[u] = 0;
      child_ext_origs.push_back(std::move(c_ext));
      child_att_locals.push_back(std::move(c_att));
    }

    // Clear local_pos before recursing so children can safely reuse it.
    for (std::size_t i = 0; i < k; ++i) {
      local_pos[raw[sid].ext_orig[i]] = std::numeric_limits<std::size_t>::max();
    }
    for (std::size_t j = 0; j < m; ++j) {
      local_pos[raw[sid].int_orig[j]] = std::numeric_limits<std::size_t>::max();
    }

    raw[sid].child_att_local = std::move(child_att_locals);
    for (std::size_t c = 0; c < child_pools.size(); ++c) {
      const std::size_t cid =
          self(self, sid, depth + 1, std::move(child_ext_origs[c]), std::move(child_pools[c]));
      raw[sid].child_steps.push_back(cid);
    }
    return sid;
  };

  build(build, kNoStep, 0, {}, std::move(all_nodes));

  // Step 2: Bottom-up post-order canonicalization of nonterminals and HRG productions.
  // Nonterminal identity is exact sorted projected port_types (and NodeTypes).
  // Interface cluster ID groups nonterminals by (rank, dominant L1 family).
  std::map<std::vector<NodeType>, std::uint32_t> nt_map;
  std::map<std::pair<std::size_t, std::uint8_t>, std::uint32_t> iface_map;
  std::map<std::string, std::uint32_t> rule_map;

  auto get_or_create_nt = [&](const std::vector<NodeType>& sorted_ntypes) -> std::uint32_t {
    const auto it = nt_map.find(sorted_ntypes);
    if (it != nt_map.end()) return it->second;
    const auto nid = static_cast<std::uint32_t>(result.grammar.nonterminals.size());
    Nonterminal nt{};
    nt.id = nid;
    nt.rank = sorted_ntypes.size();
    nt.port_node_types = sorted_ntypes;
    nt.port_types.reserve(sorted_ntypes.size());
    std::array<std::size_t, TypeLattice::kLevel1Count> fcnt{};
    for (const auto& t : sorted_ntypes) {
      nt.port_types.push_back(t.port_code(level));
      if (t.l1 < TypeLattice::kLevel1Count) fcnt[t.l1]++;
    }
    std::uint8_t dom_f = 0;
    std::size_t best_c = 0;
    for (std::size_t f = 0; f < TypeLattice::kLevel1Count; ++f) {
      if (fcnt[f] > best_c) {
        best_c = fcnt[f];
        dom_f = static_cast<std::uint8_t>(f);
      }
    }
    const auto ikey = std::make_pair(nt.rank, dom_f);
    auto [iit, ifresh] = iface_map.emplace(ikey, static_cast<std::uint32_t>(iface_map.size()));
    (void)ifresh;
    nt.interface_id = iit->second;
    result.grammar.nonterminals.push_back(std::move(nt));
    result.grammar.rules_by_nt.emplace_back();
    nt_map.emplace(sorted_ntypes, nid);
    return nid;
  };

  // Ensure Axiom (rank 0, empty port list) always has ID 0.
  result.grammar.axiom_nonterminal = get_or_create_nt({});

  result.derivation.root_step = 0;
  result.derivation.steps.resize(raw.size());

  // Post-order recursion returns (canonical_nt_id, port_new_to_old).
  auto canonicalize = [&](auto&& self, std::size_t sid)
      -> std::pair<std::uint32_t, std::vector<std::size_t>> {
    detail::RawNode& rn = raw[sid];
    const std::size_t k = rn.ext_orig.size();
    const std::size_t m = rn.int_orig.size();
    const std::size_t ccount = rn.child_steps.size();

    // Canonicalize children first and apply each child's port permutation to our attachment list.
    std::vector<std::uint32_t> child_nts(ccount, 0);
    std::vector<std::vector<std::size_t>> child_att(ccount);
    for (std::size_t c = 0; c < ccount; ++c) {
      auto [cnt_id, c_new_to_old] = self(self, rn.child_steps[c]);
      child_nts[c] = cnt_id;
      const auto& old_att = rn.child_att_local[c];
      child_att[c].resize(old_att.size());
      for (std::size_t j = 0; j < old_att.size(); ++j) {
        child_att[c][j] = old_att[c_new_to_old[j]];
      }
    }

    // Build local degrees and incident edge-kind signatures to order ports within equal types.
    std::vector<std::size_t> local_deg(k + m, 0);
    std::vector<std::vector<std::uint8_t>> local_ekinds(k + m);
    for (const auto& e : rn.local_edges) {
      ++local_deg[e.u];
      ++local_deg[e.v];
      local_ekinds[e.u].push_back(static_cast<std::uint8_t>(e.kind));
      local_ekinds[e.v].push_back(static_cast<std::uint8_t>(e.kind));
    }
    for (auto& ek : local_ekinds) std::sort(ek.begin(), ek.end());

    // Canonical port ordering (primary key: projected NodeType so port_types are strictly sorted!).
    std::vector<std::size_t> port_new_to_old(k);
    std::iota(port_new_to_old.begin(), port_new_to_old.end(), static_cast<std::size_t>(0));
    std::vector<NodeType> ext_proj(k);
    for (std::size_t i = 0; i < k; ++i) {
      ext_proj[i] = g.nodes[rn.ext_orig[i]].type.project_to_level(level);
    }
    std::sort(port_new_to_old.begin(), port_new_to_old.end(),
              [&](std::size_t a, std::size_t b) {
                if (ext_proj[a] != ext_proj[b]) return ext_proj[a] < ext_proj[b];
                if (local_deg[a] != local_deg[b]) return local_deg[a] < local_deg[b];
                if (local_ekinds[a] != local_ekinds[b]) return local_ekinds[a] < local_ekinds[b];
                return a < b;
              });

    std::vector<std::size_t> port_old_to_new(k, 0);
    std::vector<NodeType> sorted_port_ntypes(k);
    for (std::size_t j = 0; j < k; ++j) {
      port_old_to_new[port_new_to_old[j]] = j;
      sorted_port_ntypes[j] = ext_proj[port_new_to_old[j]];
    }
    const std::uint32_t nt_id = get_or_create_nt(sorted_port_ntypes);

    // Canonical internal node ordering.
    std::vector<NodeType> int_proj(m);
    std::vector<std::vector<std::size_t>> int_port_nbrs(m);
    for (std::size_t j = 0; j < m; ++j) {
      int_proj[j] = g.nodes[rn.int_orig[j]].type.project_to_level(level);
    }
    for (const auto& e : rn.local_edges) {
      if (e.u < k && e.v >= k) int_port_nbrs[e.v - k].push_back(port_old_to_new[e.u]);
      if (e.v < k && e.u >= k) int_port_nbrs[e.u - k].push_back(port_old_to_new[e.v]);
    }
    for (auto& pn : int_port_nbrs) std::sort(pn.begin(), pn.end());

    std::vector<std::size_t> int_new_to_old(m);
    std::iota(int_new_to_old.begin(), int_new_to_old.end(), static_cast<std::size_t>(0));
    std::sort(int_new_to_old.begin(), int_new_to_old.end(),
              [&](std::size_t a, std::size_t b) {
                if (int_proj[a] != int_proj[b]) return int_proj[a] < int_proj[b];
                if (local_deg[k + a] != local_deg[k + b]) return local_deg[k + a] < local_deg[k + b];
                if (int_port_nbrs[a] != int_port_nbrs[b]) return int_port_nbrs[a] < int_port_nbrs[b];
                if (local_ekinds[k + a] != local_ekinds[k + b]) {
                  return local_ekinds[k + a] < local_ekinds[k + b];
                }
                return a < b;
              });
    std::vector<std::size_t> int_old_to_new(m, 0);
    for (std::size_t j = 0; j < m; ++j) int_old_to_new[int_new_to_old[j]] = j;

    std::vector<std::size_t> local_old_to_new(k + m, 0);
    for (std::size_t i = 0; i < k; ++i) local_old_to_new[i] = port_old_to_new[i];
    for (std::size_t j = 0; j < m; ++j) local_old_to_new[k + j] = k + int_old_to_new[j];

    // Remap terminal edges and sort canonically.
    std::vector<HRGEdge> norm_edges;
    norm_edges.reserve(rn.local_edges.size());
    for (const auto& e : rn.local_edges) {
      std::size_t nu = local_old_to_new[e.u];
      std::size_t nv = local_old_to_new[e.v];
      if (nu > nv) std::swap(nu, nv);
      norm_edges.push_back(HRGEdge{nu, nv, e.kind, e.weight});
    }
    std::sort(norm_edges.begin(), norm_edges.end(), [](const HRGEdge& a, const HRGEdge& b) {
      if (a.u != b.u) return a.u < b.u;
      if (a.v != b.v) return a.v < b.v;
      return static_cast<std::uint8_t>(a.kind) < static_cast<std::uint8_t>(b.kind);
    });

    // Remap child hyperedges and sort (synchronized with child_steps!).
    struct ChildEntry {
      HRGChildHyperedge he;
      std::size_t step_id;
    };
    std::vector<ChildEntry> norm_children;
    norm_children.reserve(ccount);
    for (std::size_t c = 0; c < ccount; ++c) {
      HRGChildHyperedge he{};
      he.nonterminal_id = child_nts[c];
      he.attachment_ports.reserve(child_att[c].size());
      for (std::size_t a : child_att[c]) he.attachment_ports.push_back(local_old_to_new[a]);
      norm_children.push_back(ChildEntry{std::move(he), rn.child_steps[c]});
    }
    std::sort(norm_children.begin(), norm_children.end(),
              [](const ChildEntry& a, const ChildEntry& b) {
                if (a.he.nonterminal_id != b.he.nonterminal_id) {
                  return a.he.nonterminal_id < b.he.nonterminal_id;
                }
                return a.he.attachment_ports < b.he.attachment_ports;
              });

    // Compute relative coordinates of internal nodes around external port centroid
    // (or around internal centroid for rank-0 axiom).
    double anchor_x = 0.0;
    double anchor_y = 0.0;
    if (k > 0) {
      for (std::size_t i = 0; i < k; ++i) {
        anchor_x += g.nodes[rn.ext_orig[i]].x;
        anchor_y += g.nodes[rn.ext_orig[i]].y;
      }
      anchor_x /= static_cast<double>(k);
      anchor_y /= static_cast<double>(k);
    } else if (m > 0) {
      for (std::size_t j = 0; j < m; ++j) {
        anchor_x += g.nodes[rn.int_orig[j]].x;
        anchor_y += g.nodes[rn.int_orig[j]].y;
      }
      anchor_x /= static_cast<double>(m);
      anchor_y /= static_cast<double>(m);
    }

    std::vector<HRGInternalNode> norm_internals;
    norm_internals.reserve(m);
    std::vector<std::size_t> ordered_orig_ids;
    ordered_orig_ids.reserve(m);
    std::vector<TypedNode> ordered_orig_nodes;
    ordered_orig_nodes.reserve(m);
    for (std::size_t j = 0; j < m; ++j) {
      const std::size_t oid = rn.int_orig[int_new_to_old[j]];
      const TypedNode& nd = g.nodes[oid];
      ordered_orig_ids.push_back(oid);
      ordered_orig_nodes.push_back(nd);
      norm_internals.push_back(HRGInternalNode{
          nd.x - anchor_x, nd.y - anchor_y, nd.type, nd.attr});
    }

    // Compute structural & urban resilience motif tags for this step occurrence.
    bool occ_cross_tri = false;
    bool occ_pos_ricci = false;
    for (std::size_t ei : rn.orig_edge_ids) {
      if (edge_in_cross_tri[ei]) occ_cross_tri = true;
      if (ricci[ei] > 0.0) occ_pos_ricci = true;
    }
    bool occ_dendritic = (k == 1);
    for (const auto& ce : norm_children) {
      if (ce.he.attachment_ports.size() == 1) occ_dendritic = true;
    }
    bool occ_lifeline_red = false;
    for (std::size_t oid : ordered_orig_ids) {
      if (TypeLattice::is_lifeline_or_civic(g.nodes[oid].type) && non_bridge_deg[oid] >= 2) {
        occ_lifeline_red = true;
        break;
      }
    }
    if (!occ_lifeline_red) {
      for (std::size_t i = 0; i < k; ++i) {
        const std::size_t oid = rn.ext_orig[i];
        if (TypeLattice::is_lifeline_or_civic(g.nodes[oid].type) && non_bridge_deg[oid] >= 2 &&
            local_deg[i] >= 1) {
          occ_lifeline_red = true;
          break;
        }
      }
    }

    // Build canonical rule signature string (independent of arbitrary nonterminal IDs
    // by encoding exact sorted port types and child port types!).
    std::string key;
    key.reserve(128);
    key += "P[";
    for (const auto& pt : sorted_port_ntypes) {
      key += std::to_string(pt.l1) + "." + std::to_string(pt.l2) + "." + std::to_string(pt.l3) + ",";
    }
    key += "]I[";
    for (std::size_t j = 0; j < m; ++j) {
      const NodeType pt = ordered_orig_nodes[j].type.project_to_level(level);
      key += std::to_string(pt.l1) + "." + std::to_string(pt.l2) + "." + std::to_string(pt.l3) + ",";
    }
    key += "]E[";
    for (const auto& e : norm_edges) {
      key += std::to_string(e.u) + "-" + std::to_string(e.v) + ":" +
             std::to_string(static_cast<unsigned>(e.kind));
      if (opt.exact_edge_weights) {
        key += "@" + std::to_string(static_cast<std::int64_t>(std::llround(e.weight * 1e6)));
      }
      key += ",";
    }
    key += "]C[";
    for (const auto& ce : norm_children) {
      const auto& cnt = result.grammar.nonterminals[ce.he.nonterminal_id];
      key += "(";
      for (const auto& pt : cnt.port_node_types) {
        key += std::to_string(pt.l1) + "." + std::to_string(pt.l2) + "." + std::to_string(pt.l3) + ";";
      }
      key += "|";
      for (std::size_t a : ce.he.attachment_ports) key += std::to_string(a) + ",";
      key += ")";
    }
    key += "]";

    std::uint32_t rid = 0;
    const auto rit = rule_map.find(key);
    if (rit == rule_map.end()) {
      rid = static_cast<std::uint32_t>(result.grammar.rules.size());
      HRGRule rule{};
      rule.id = rid;
      rule.lhs_nonterminal = nt_id;
      rule.boundary_rank = k;
      rule.external_ports.resize(k);
      std::iota(rule.external_ports.begin(), rule.external_ports.end(), static_cast<std::size_t>(0));
      rule.internal_nodes = std::move(norm_internals);
      rule.terminal_edges = std::move(norm_edges);
      rule.child_hyperedges.reserve(norm_children.size());
      for (const auto& ce : norm_children) rule.child_hyperedges.push_back(ce.he);
      rule.count = 1;
      rule.has_cross_type_triad = occ_cross_tri;
      rule.has_positive_ricci_bridge = occ_pos_ricci;
      rule.is_dendritic_cut_rule = occ_dendritic;
      rule.has_lifeline_redundancy = occ_lifeline_red;
      rule.canonical_key = key;
      result.grammar.rules.push_back(std::move(rule));
      result.grammar.rules_by_nt[nt_id].push_back(rid);
      rule_map.emplace(std::move(key), rid);
    } else {
      rid = rit->second;
      HRGRule& rule = result.grammar.rules[rid];
      rule.count++;
      rule.has_cross_type_triad = rule.has_cross_type_triad || occ_cross_tri;
      rule.has_positive_ricci_bridge = rule.has_positive_ricci_bridge || occ_pos_ricci;
      rule.is_dendritic_cut_rule = rule.is_dendritic_cut_rule || occ_dendritic;
      rule.has_lifeline_redundancy = rule.has_lifeline_redundancy || occ_lifeline_red;
    }

    DerivationStep step{};
    step.step_id = sid;
    step.parent_step = rn.parent;
    step.depth = rn.depth;
    step.nonterminal_id = nt_id;
    step.rule_id = rid;
    step.child_steps.reserve(norm_children.size());
    for (const auto& ce : norm_children) step.child_steps.push_back(ce.step_id);
    step.orig_internal_ids = std::move(ordered_orig_ids);
    step.orig_internal_nodes = std::move(ordered_orig_nodes);
    result.derivation.steps[sid] = std::move(step);

    return {nt_id, std::move(port_new_to_old)};
  };

  canonicalize(canonicalize, 0);

  // Step 3: Exact Chi-Geman (1998) MLE probabilities and MDL description lengths.
  const double log2_vocab = detail::safe_log2(
      static_cast<double>(std::max<std::size_t>(2, result.grammar.type_vocab_size)));
  const double log2_ekinds = detail::safe_log2(static_cast<double>(TypeLattice::kEdgeKindCount));
  const double log2_nts = detail::safe_log2(
      static_cast<double>(std::max<std::size_t>(2, result.grammar.nonterminals.size())));

  for (std::size_t nid = 0; nid < result.grammar.rules_by_nt.size(); ++nid) {
    const auto& rids = result.grammar.rules_by_nt[nid];
    std::size_t total = 0;
    for (std::uint32_t rid : rids) total += result.grammar.rules[rid].count;
    for (std::uint32_t rid : rids) {
      HRGRule& r = result.grammar.rules[rid];
      r.probability = total > 0
                          ? static_cast<double>(r.count) / static_cast<double>(total)
                          : (rids.empty() ? 0.0 : 1.0 / static_cast<double>(rids.size()));

      const std::size_t k = r.boundary_rank;
      const std::size_t m = r.internal_nodes.size();
      const double log2_local = detail::safe_log2(static_cast<double>(std::max<std::size_t>(2, k + m)));
      double bits = detail::safe_log2(static_cast<double>(m + 2));
      bits += static_cast<double>(m) * log2_vocab;
      bits += detail::safe_log2(static_cast<double>(r.terminal_edges.size() + 1));
      bits += static_cast<double>(r.terminal_edges.size()) * (2.0 * log2_local + log2_ekinds);
      bits += detail::safe_log2(static_cast<double>(r.child_hyperedges.size() + 1));
      for (const auto& ch : r.child_hyperedges) {
        bits += log2_nts + static_cast<double>(ch.attachment_ports.size()) * log2_local;
      }
      r.rule_mdl_bits = std::max(1.0, bits);
    }
  }

  return result;
}

// Lossless derivation replay: reconstructs the exact TypedGraph purely by executing
// the induced canonical HRG productions along the recorded derivation tree.
// When `align_original_ids` is true, vertices are placed in their original 0..N-1
// indexing so `replayed.equals_typed(original)` can be checked directly.
struct ReplayResult {
  TypedGraph graph{};
  std::vector<std::size_t> orig_to_replayed;
};

inline ReplayResult replay_derivation_with_bijection(const TypedHRGResult& induced,
                                                     bool use_exact_coords = true) {
  ReplayResult out{};
  if (induced.derivation.steps.empty()) return out;

  const std::size_t n_expected = induced.grammar.source_node_count;
  out.orig_to_replayed.assign(n_expected, std::numeric_limits<std::size_t>::max());

  auto exec = [&](auto&& self,
                  std::size_t step_id,
                  const std::vector<std::size_t>& ext_global) -> void {
    const DerivationStep& step = induced.derivation.steps[step_id];
    const HRGRule& rule = induced.grammar.rules[step.rule_id];
    const std::size_t k = rule.boundary_rank;
    const std::size_t m = rule.internal_nodes.size();

    double cx = 0.0;
    double cy = 0.0;
    if (!ext_global.empty()) {
      for (std::size_t gid : ext_global) {
        cx += out.graph.nodes[gid].x;
        cy += out.graph.nodes[gid].y;
      }
      cx /= static_cast<double>(ext_global.size());
      cy /= static_cast<double>(ext_global.size());
    }

    std::vector<std::size_t> local_to_global(k + m, 0);
    for (std::size_t i = 0; i < k && i < ext_global.size(); ++i) {
      local_to_global[i] = ext_global[i];
    }
    for (std::size_t j = 0; j < m; ++j) {
      const HRGInternalNode& in = rule.internal_nodes[j];
      double nx = cx + in.dx;
      double ny = cy + in.dy;
      NodeType nt = in.type;
      NodeAttributes na = in.attr;
      if (use_exact_coords && j < step.orig_internal_nodes.size()) {
        nx = step.orig_internal_nodes[j].x;
        ny = step.orig_internal_nodes[j].y;
        // Preserve projected type strictly from the canonical HRG rule; refine L2/L3 if level < 3.
        if (induced.grammar.level < 3) {
          nt = step.orig_internal_nodes[j].type;
          nt.l1 = in.type.l1;
          if (induced.grammar.level == 2) nt.l2 = in.type.l2;
        }
        na = step.orig_internal_nodes[j].attr;
      }
      const std::size_t gid = out.graph.add_node(nx, ny, nt, na);
      local_to_global[k + j] = gid;
      if (j < step.orig_internal_ids.size() && step.orig_internal_ids[j] < n_expected) {
        out.orig_to_replayed[step.orig_internal_ids[j]] = gid;
      }
    }

    // All edges are created strictly from the canonical HRGRule::terminal_edges!
    for (const auto& e : rule.terminal_edges) {
      if (e.u < local_to_global.size() && e.v < local_to_global.size()) {
        out.graph.add_edge(local_to_global[e.u], local_to_global[e.v], e.kind, e.weight);
      }
    }

    // Recurse into child hyperedges strictly via canonical attachment ports!
    const std::size_t n_ch = std::min(rule.child_hyperedges.size(), step.child_steps.size());
    for (std::size_t c = 0; c < n_ch; ++c) {
      const auto& he = rule.child_hyperedges[c];
      std::vector<std::size_t> child_ext;
      child_ext.reserve(he.attachment_ports.size());
      for (std::size_t ap : he.attachment_ports) {
        child_ext.push_back(local_to_global[ap]);
      }
      self(self, step.child_steps[c], child_ext);
    }
  };

  exec(exec, induced.derivation.root_step, {});
  return out;
}

// Replays the derivation tree and aligns vertex indices back to 0..N-1 so the
// returned TypedGraph can be compared directly against the input TypedGraph.
inline TypedGraph replay_derivation(const TypedHRGResult& induced) {
  const ReplayResult raw = replay_derivation_with_bijection(induced, true);
  const std::size_t n = raw.graph.node_count();
  if (n == 0 || raw.orig_to_replayed.size() != n) return raw.graph;

  std::vector<std::size_t> rep_to_orig(n, std::numeric_limits<std::size_t>::max());
  bool valid_bij = true;
  for (std::size_t o = 0; o < n; ++o) {
    const std::size_t r = raw.orig_to_replayed[o];
    if (r >= n || rep_to_orig[r] != std::numeric_limits<std::size_t>::max()) {
      valid_bij = false;
      break;
    }
    rep_to_orig[r] = o;
  }
  if (!valid_bij) return raw.graph;

  TypedGraph aligned{};
  for (std::size_t o = 0; o < n; ++o) {
    const TypedNode& nd = raw.graph.nodes[raw.orig_to_replayed[o]];
    aligned.add_node(nd.x, nd.y, nd.type, nd.attr);
  }
  for (const auto& e : raw.graph.edges) {
    aligned.add_edge(rep_to_orig[e.u], rep_to_orig[e.v], e.kind, e.weight);
  }
  return aligned;
}

// Prequential cross-city MDL transfer codelength (bits per target node):
// -(1 / |V_target|) * sum_{t in T_target} log2 p_hat_source(r_t | X_t)
// using hierarchical backoff: exact rule signature -> interface-type class ->
// uniform rule-cost penalty for unseen productions.
inline double prequential_codelength(const TypedHRG& source_grammar,
                                     const TypedHRGResult& target_city,
                                     double laplace_alpha = 0.5) {
  const std::size_t n_target = target_city.grammar.source_node_count;
  if (n_target == 0 || target_city.derivation.steps.empty()) return 0.0;
  const double alpha =
      (std::isfinite(laplace_alpha) && laplace_alpha > 1e-9) ? laplace_alpha : 0.5;

  // Index source nonterminals by exact sorted port_node_types.
  std::map<std::vector<NodeType>, std::uint32_t> src_nt_by_ports;
  for (const auto& nt : source_grammar.nonterminals) {
    src_nt_by_ports.emplace(nt.port_node_types, nt.id);
  }
  std::vector<std::size_t> src_nt_totals(source_grammar.nonterminals.size(), 0);
  std::map<std::pair<std::uint32_t, std::string>, std::size_t> src_rule_counts;
  // Interface-class counts: (boundary_rank, is_dendritic, has_pos_ricci, child_count)
  using ClassKey = std::tuple<std::size_t, bool, bool, std::size_t>;
  std::map<ClassKey, std::size_t> src_class_counts;
  std::map<std::size_t, std::size_t> src_rank_counts;
  std::size_t src_total_uses = 0;

  for (const auto& r : source_grammar.rules) {
    if (r.lhs_nonterminal < src_nt_totals.size()) {
      src_nt_totals[r.lhs_nonterminal] += r.count;
    }
    src_rule_counts[{r.lhs_nonterminal, r.canonical_key}] += r.count;
    src_class_counts[{r.boundary_rank, r.is_dendritic_cut_rule,
                      r.has_positive_ricci_bridge, r.child_hyperedges.size()}] += r.count;
    src_rank_counts[r.boundary_rank] += r.count;
    src_total_uses += r.count;
  }
  const std::size_t n_classes = std::max<std::size_t>(1, src_class_counts.size());

  double total_bits = 0.0;
  for (const auto& step : target_city.derivation.steps) {
    const HRGRule& tr = target_city.grammar.rules[step.rule_id];
    const Nonterminal& tnt = target_city.grammar.nonterminals[step.nonterminal_id];
    const ClassKey ckey{tr.boundary_rank, tr.is_dendritic_cut_rule,
                        tr.has_positive_ricci_bridge, tr.child_hyperedges.size()};

    const auto ntit = src_nt_by_ports.find(tnt.port_node_types);
    if (ntit != src_nt_by_ports.end()) {
      const std::uint32_t snt = ntit->second;
      const std::size_t n_uses = src_nt_totals[snt];
      const std::size_t k_rules = source_grammar.rules_by_nt[snt].size();
      const double denom =
          static_cast<double>(n_uses) + alpha * static_cast<double>(k_rules + 1);

      const auto rit = src_rule_counts.find({snt, tr.canonical_key});
      if (rit != src_rule_counts.end()) {
        // Level 1: Exact nonterminal + exact rule signature match.
        const double p = (static_cast<double>(rit->second) + alpha) / denom;
        total_bits += -detail::safe_log2(std::max(p, 1e-15));
      } else {
        // Level 2a: Seen nonterminal, unseen rule -> escape + interface-class backoff.
        const double p_esc = alpha / denom;
        const auto cit = src_class_counts.find(ckey);
        if (cit != src_class_counts.end() && src_total_uses > 0) {
          const double p_cls =
              (static_cast<double>(cit->second) + alpha) /
              (static_cast<double>(src_total_uses) + alpha * static_cast<double>(n_classes + 1));
          total_bits += -detail::safe_log2(std::max(p_esc * p_cls, 1e-15)) +
                        0.35 * tr.rule_mdl_bits;
        } else {
          total_bits += -detail::safe_log2(std::max(p_esc, 1e-15)) + tr.rule_mdl_bits;
        }
      }
    } else {
      // Unseen nonterminal interface -> backoff to interface-class / rank -> uniform penalty.
      const auto cit = src_class_counts.find(ckey);
      const auto rkit = src_rank_counts.find(tr.boundary_rank);
      if (cit != src_class_counts.end() && src_total_uses > 0) {
        const double p_cls =
            (static_cast<double>(cit->second) + alpha) /
            (static_cast<double>(src_total_uses) + alpha * static_cast<double>(n_classes + 1));
        total_bits += -detail::safe_log2(std::max(p_cls, 1e-15)) + 0.5 * tr.rule_mdl_bits;
      } else if (rkit != src_rank_counts.end() && src_total_uses > 0) {
        const double p_rk =
            (static_cast<double>(rkit->second) + alpha) /
            (static_cast<double>(src_total_uses) + alpha * static_cast<double>(src_rank_counts.size() + 1));
        total_bits += -detail::safe_log2(std::max(p_rk, 1e-15)) + 0.75 * tr.rule_mdl_bits;
      } else {
        // Level 3: Completely unseen rank and production -> uniform rule-cost penalty.
        total_bits += detail::safe_log2(
                          static_cast<double>(source_grammar.rules.size() + 2)) +
                      tr.rule_mdl_bits;
      }
    }
  }

  return detail::sanitize_finite(total_bits / static_cast<double>(n_target), 0.0);
}

// ============================================================================
// 5. Six-Family Derivation-Process Feature Analyzer
// ============================================================================

struct DerivationFeatureVector {
  // Family 1: Grammatical Information Theory
  double rule_shannon_entropy = 0.0;
  double conditional_nt_entropy = 0.0;
  double branching_entropy_rate = 0.0;
  double branching_spectral_radius = 0.0;
  double kl_div_from_null = 0.0;
  double mdl_bits_per_node = 0.0;
  double mdl_compression_ratio = 0.0;

  // Family 2: Syntax-Tree Geometry & Fractal Dimension
  double syntax_tree_fractal_dim = 0.0;
  double syntax_tree_fractal_r2 = 0.0;
  double horton_strahler_ratio = 0.0;
  double sackin_imbalance_norm = 0.0;
  double colless_imbalance_norm = 0.0;
  double depth_size_exponent = 0.0;

  // Family 3: Rule-Spectrum & Urban Resilience Motifs
  double zipf_slope = 0.0;
  double cross_type_triadic_rule_freq = 0.0;
  double civic_lifeline_redundancy_rate = 0.0;
  double positive_ricci_bridge_density = 0.0;
  double dendritic_cut_rule_fraction = 0.0;
  double mean_boundary_port_rank = 0.0;

  // Family 4: Cross-Level Ontological Entropy
  double l1_shannon_entropy = 0.0;
  double cond_entropy_l2_given_l1 = 0.0;
  double cond_entropy_l3_given_l2 = 0.0;
  double cross_family_edge_mixing = 0.0;

  // Family 5: Derivation-Step Resilience Trajectories
  double percolation_pc_final = 1.0;
  double percolation_pc_auc = 1.0;
  double gmcc_survival_final = 0.0;
  double gmcc_survival_auc = 0.0;
  double schneider_r_targeted = 0.0;
  double schneider_r_random = 0.0;
  double algebraic_connectivity_l2 = 0.0;
  double mean_forman_ricci = 0.0;
  double lifeline_reachability_under_shock = 0.0;

  std::array<std::pair<const char*, double>, 32> named_features() const noexcept {
    return {{
        {"rule_shannon_entropy", rule_shannon_entropy},
        {"conditional_nt_entropy", conditional_nt_entropy},
        {"branching_entropy_rate", branching_entropy_rate},
        {"branching_spectral_radius", branching_spectral_radius},
        {"kl_div_from_null", kl_div_from_null},
        {"mdl_bits_per_node", mdl_bits_per_node},
        {"mdl_compression_ratio", mdl_compression_ratio},
        {"syntax_tree_fractal_dim", syntax_tree_fractal_dim},
        {"syntax_tree_fractal_r2", syntax_tree_fractal_r2},
        {"horton_strahler_ratio", horton_strahler_ratio},
        {"sackin_imbalance_norm", sackin_imbalance_norm},
        {"colless_imbalance_norm", colless_imbalance_norm},
        {"depth_size_exponent", depth_size_exponent},
        {"zipf_slope", zipf_slope},
        {"cross_type_triadic_rule_freq", cross_type_triadic_rule_freq},
        {"civic_lifeline_redundancy_rate", civic_lifeline_redundancy_rate},
        {"positive_ricci_bridge_density", positive_ricci_bridge_density},
        {"dendritic_cut_rule_fraction", dendritic_cut_rule_fraction},
        {"mean_boundary_port_rank", mean_boundary_port_rank},
        {"l1_shannon_entropy", l1_shannon_entropy},
        {"cond_entropy_l2_given_l1", cond_entropy_l2_given_l1},
        {"cond_entropy_l3_given_l2", cond_entropy_l3_given_l2},
        {"cross_family_edge_mixing", cross_family_edge_mixing},
        {"percolation_pc_final", percolation_pc_final},
        {"percolation_pc_auc", percolation_pc_auc},
        {"gmcc_survival_final", gmcc_survival_final},
        {"gmcc_survival_auc", gmcc_survival_auc},
        {"schneider_r_targeted", schneider_r_targeted},
        {"schneider_r_random", schneider_r_random},
        {"algebraic_connectivity_l2", algebraic_connectivity_l2},
        {"mean_forman_ricci", mean_forman_ricci},
        {"lifeline_reachability_under_shock", lifeline_reachability_under_shock}
    }};
  }

  bool all_finite() const noexcept {
    for (const auto& [name, val] : named_features()) {
      (void)name;
      if (!std::isfinite(val)) return false;
    }
    return true;
  }
};

struct FeatureOptions {
  std::uint64_t seed = 0xD321FA7EULL;
  std::size_t mc_trials = 16;
  std::size_t max_trajectory_stages = 8;
  bool compute_null_kl = true;
};

namespace detail {

// Song-Havlin-Makse (2005, 2007) exact greedy-coloring box-covering fractal dimension
// on an undirected derivation tree T.
inline std::pair<double, double> tree_box_covering_fractal_dim(const DerivationTree& tree) {
  const std::size_t n = tree.steps.size();
  if (n <= 1) return {0.0, 0.0};

  std::vector<std::vector<std::size_t>> tadj(n);
  for (const auto& st : tree.steps) {
    for (std::size_t c : st.child_steps) {
      if (c < n) {
        tadj[st.step_id].push_back(c);
        tadj[c].push_back(st.step_id);
      }
    }
  }

  // All-pairs tree shortest distances (BFS from each tree node; trees have O(N/max_leaf) nodes).
  std::vector<std::vector<std::size_t>> dist(n, std::vector<std::size_t>(n, 0));
  std::size_t diam = 0;
  std::vector<std::size_t> q;
  q.reserve(n);
  for (std::size_t src = 0; src < n; ++src) {
    std::fill(dist[src].begin(), dist[src].end(), std::numeric_limits<std::size_t>::max());
    dist[src][src] = 0;
    q.clear();
    q.push_back(src);
    std::size_t head = 0;
    while (head < q.size()) {
      const std::size_t u = q[head++];
      if (dist[src][u] > diam) diam = dist[src][u];
      for (std::size_t v : tadj[u]) {
        if (dist[src][v] == std::numeric_limits<std::size_t>::max()) {
          dist[src][v] = dist[src][u] + 1;
          q.push_back(v);
        }
      }
    }
  }

  const std::size_t max_lb = std::max<std::size_t>(2, std::min<std::size_t>(diam, std::max<std::size_t>(2, diam / 2 + 1)));
  std::vector<double> log_lb;
  std::vector<double> log_nb;
  std::vector<std::size_t> color(n, 0);
  std::vector<std::uint8_t> used;

  for (std::size_t lb = 1; lb <= max_lb; ++lb) {
    std::size_t nb = 0;
    if (lb == 1) {
      nb = n;
    } else {
      // Greedy coloring of the dual graph G_lb where edge (u, v) iff dist(u, v) >= lb.
      // Every color class forms a valid box of diameter < lb.
      std::fill(color.begin(), color.end(), std::numeric_limits<std::size_t>::max());
      for (std::size_t u = 0; u < n; ++u) {
        used.assign(nb + 1, 0);
        for (std::size_t v = 0; v < u; ++v) {
          if (dist[u][v] >= lb && color[v] < used.size()) {
            used[color[v]] = 1;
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

  const OlsResult fit = ols_fit(log_lb, log_nb);
  return {std::max(0.0, -fit.slope), fit.r2};
}

struct TreeGeometryMetrics {
  double fractal_dim = 0.0;
  double fractal_r2 = 0.0;
  double horton_strahler_ratio = 1.0;
  double sackin_imbalance_norm = 0.0;
  double colless_imbalance_norm = 0.0;
  double depth_size_exponent = 0.0;
};

inline TreeGeometryMetrics analyze_derivation_tree_geometry(const DerivationTree& tree) {
  TreeGeometryMetrics out{};
  const std::size_t n = tree.steps.size();
  if (n <= 1) return out;

  const auto [fd, fr2] = tree_box_covering_fractal_dim(tree);
  out.fractal_dim = fd;
  out.fractal_r2 = fr2;

  // Post-order computation of Horton-Strahler order, leaf counts, Sackin, and Colless.
  std::vector<std::size_t> order(n, 1);
  std::vector<std::size_t> leaf_count(n, 0);
  std::size_t total_leaves = 0;
  double sum_leaf_depth = 0.0;
  double colless_raw = 0.0;

  auto dfs = [&](auto&& self, std::size_t sid) -> void {
    const DerivationStep& st = tree.steps[sid];
    if (st.child_steps.empty()) {
      order[sid] = 1;
      leaf_count[sid] = 1;
      ++total_leaves;
      sum_leaf_depth += static_cast<double>(st.depth);
      return;
    }
    std::size_t max_o = 0;
    std::size_t max_cnt = 0;
    std::size_t lmin = std::numeric_limits<std::size_t>::max();
    std::size_t lmax = 0;
    std::size_t lsum = 0;
    for (std::size_t c : st.child_steps) {
      self(self, c);
      lsum += leaf_count[c];
      lmin = std::min(lmin, leaf_count[c]);
      lmax = std::max(lmax, leaf_count[c]);
      if (order[c] > max_o) {
        max_o = order[c];
        max_cnt = 1;
      } else if (order[c] == max_o) {
        ++max_cnt;
      }
    }
    leaf_count[sid] = lsum;
    order[sid] = (max_cnt >= 2) ? (max_o + 1) : max_o;
    if (st.child_steps.size() >= 2) {
      colless_raw += static_cast<double>(lmax - lmin);
    }
  };
  dfs(dfs, tree.root_step);

  // Horton-Strahler stream count N_w: nodes v with order[v] == w whose parent has order > w (or root).
  std::size_t max_order = 1;
  for (std::size_t w : order) max_order = std::max(max_order, w);
  std::vector<std::size_t> streams(max_order + 1, 0);
  for (std::size_t sid = 0; sid < n; ++sid) {
    const std::size_t p = tree.steps[sid].parent_step;
    if (p == kNoStep || order[p] != order[sid]) {
      ++streams[order[sid]];
    }
  }
  if (max_order >= 2) {
    double ratio_sum = 0.0;
    std::size_t ratio_cnt = 0;
    for (std::size_t w = 1; w < max_order; ++w) {
      if (streams[w + 1] > 0) {
        ratio_sum += static_cast<double>(streams[w]) / static_cast<double>(streams[w + 1]);
        ++ratio_cnt;
      }
    }
    out.horton_strahler_ratio = ratio_cnt > 0 ? (ratio_sum / static_cast<double>(ratio_cnt)) : 1.0;
  } else {
    out.horton_strahler_ratio = 1.0;
  }

  // Normalized Sackin index relative to balanced binary baseline and caterpillar ceiling.
  if (total_leaves >= 3) {
    const std::size_t L = total_leaves;
    std::size_t floor_log2 = 0;
    while ((static_cast<std::size_t>(1) << (floor_log2 + 1)) <= L) ++floor_log2;
    const std::size_t pow2 = static_cast<std::size_t>(1) << floor_log2;
    const double s_min = static_cast<double>(L * floor_log2 + 2 * (L - pow2));
    const double s_max = static_cast<double>(L * (L + 1) / 2 - 1);
    if (s_max > s_min) {
      out.sackin_imbalance_norm = std::max(0.0, (sum_leaf_depth - s_min) / (s_max - s_min));
    }
    const double c_max = 0.5 * static_cast<double>((L - 1) * (L - 2));
    if (c_max > 0.0) {
      out.colless_imbalance_norm = std::clamp(colless_raw / c_max, 0.0, 1.0);
    }
  }

  // Depth-size exponent log(mean_leaf_depth) / log(|T|).
  const double mean_leaf_depth =
      total_leaves > 0 ? (sum_leaf_depth / static_cast<double>(total_leaves)) : 1.0;
  out.depth_size_exponent = std::max(
      0.0,
      std::log(std::max(1.0, mean_leaf_depth)) /
          std::log(static_cast<double>(std::max<std::size_t>(2, n))));
  return out;
}

// Type- and degree-preserving configuration-model rewired null graph (Maslov-Sneppen swaps).
inline TypedGraph configuration_model_null(const TypedGraph& g, std::uint64_t seed) {
  const std::size_t n = g.node_count();
  const std::size_t m = g.edge_count();
  if (n < 4 || m < 2) return g;

  std::vector<TypedEdge> edges = g.edges;
  std::set<std::pair<std::size_t, std::size_t>> present;
  for (const auto& e : edges) present.insert({e.u, e.v});

  calx::random::Stream rng(seed, 0xC04F1601u,
                           static_cast<std::uint32_t>(n),
                           static_cast<std::uint32_t>(m));
  const std::size_t attempts = std::min<std::size_t>(m * 6, 4000);
  for (std::size_t a = 0; a < attempts; ++a) {
    const std::size_t i = static_cast<std::size_t>(rng.below(m));
    const std::size_t j = static_cast<std::size_t>(rng.below(m));
    if (i == j) continue;
    std::size_t u1 = edges[i].u;
    std::size_t v1 = edges[i].v;
    std::size_t u2 = edges[j].u;
    std::size_t v2 = edges[j].v;
    if (u1 == u2 || u1 == v2 || v1 == u2 || v1 == v2) continue;

    // Randomly choose pairing (u1, v2)+(u2, v1) or (u1, u2)+(v1, v2).
    std::size_t nu1 = u1;
    std::size_t nv1 = v2;
    std::size_t nu2 = u2;
    std::size_t nv2 = v1;
    if (rng.bernoulli(0.5)) {
      nv1 = u2;
      nu2 = v1;
      nv2 = v2;
    }
    if (nu1 > nv1) std::swap(nu1, nv1);
    if (nu2 > nv2) std::swap(nu2, nv2);
    if (present.count({nu1, nv1}) || present.count({nu2, nv2})) continue;

    present.erase({u1, v1});
    present.erase({u2, v2});
    present.insert({nu1, nv1});
    present.insert({nu2, nv2});
    edges[i].u = nu1;
    edges[i].v = nv1;
    edges[j].u = nu2;
    edges[j].v = nv2;
  }

  TypedGraph out{};
  for (const auto& nd : g.nodes) out.add_node(nd.x, nd.y, nd.type, nd.attr);
  for (const auto& e : edges) out.add_edge(e.u, e.v, e.kind, e.weight);
  return out;
}

// Structural rule-motif signature histogram for KL divergence against configuration null.
inline std::map<std::uint32_t, std::size_t> rule_motif_signature_hist(const TypedHRG& gr) {
  std::map<std::uint32_t, std::size_t> hist;
  for (const auto& r : gr.rules) {
    if (r.count == 0) continue;
    const std::uint32_t rk = static_cast<std::uint32_t>(std::min<std::size_t>(r.boundary_rank, 6));
    const std::uint32_t bits =
        (rk << 4) |
        (static_cast<std::uint32_t>(r.is_dendritic_cut_rule ? 1u : 0u) << 3) |
        (static_cast<std::uint32_t>(r.has_positive_ricci_bridge ? 1u : 0u) << 2) |
        (static_cast<std::uint32_t>(r.has_cross_type_triad ? 1u : 0u) << 1) |
        static_cast<std::uint32_t>(r.child_hyperedges.empty() ? 1u : 0u);
    hist[bits] += r.count;
  }
  return hist;
}

inline double branching_spectral_radius_of(const TypedHRG& gr) {
  const std::size_t K = gr.nonterminals.size();
  if (K == 0) return 0.0;
  std::vector<std::vector<double>> M(K, std::vector<double>(K, 0.0));
  for (const auto& r : gr.rules) {
    if (r.lhs_nonterminal >= K) continue;
    for (const auto& ch : r.child_hyperedges) {
      if (ch.nonterminal_id < K) {
        M[r.lhs_nonterminal][ch.nonterminal_id] += r.probability;
      }
    }
  }
  std::vector<double> v(K, 1.0);
  std::vector<double> nxt(K, 0.0);
  double rho = 0.0;
  for (int iter = 0; iter < 120; ++iter) {
    double norm_v = 0.0;
    for (double x : v) norm_v += x;
    if (norm_v <= 1e-15) return 0.0;
    double norm_nxt = 0.0;
    for (std::size_t i = 0; i < K; ++i) {
      double s = 0.0;
      for (std::size_t j = 0; j < K; ++j) s += M[i][j] * v[j];
      nxt[i] = s;
      norm_nxt += s;
    }
    if (norm_nxt <= 1e-15) return 0.0;
    rho = norm_nxt / norm_v;
    for (std::size_t i = 0; i < K; ++i) v[i] = nxt[i] / norm_nxt;
  }
  return detail::sanitize_finite(std::max(0.0, rho), 0.0);
}

}  // namespace detail

inline DerivationFeatureVector extract_derivation_features(
    const TypedGraph& g,
    const TypedHRGResult& induced,
    FeatureOptions opt = {}) {
  DerivationFeatureVector fv{};
  const TypedHRG& gr = induced.grammar;
  const DerivationTree& tree = induced.derivation;
  const std::size_t n = g.node_count();
  const std::size_t m = g.edge_count();
  const std::size_t t_steps = tree.steps.size();

  if (n == 0 || t_steps == 0) return fv;

  // == Family 1: Grammatical Information Theory ==
  std::vector<std::size_t> rule_counts;
  rule_counts.reserve(gr.rules.size());
  for (const auto& r : gr.rules) {
    if (r.count > 0) rule_counts.push_back(r.count);
  }
  fv.rule_shannon_entropy = detail::shannon_entropy_counts(rule_counts);

  // Per-nonterminal conditional entropy H(R | X = x) and weighted H(R | X).
  std::vector<double> nt_h(gr.nonterminals.size(), 0.0);
  double cond_h = 0.0;
  std::size_t total_rule_uses = 0;
  for (const auto& r : gr.rules) total_rule_uses += r.count;

  for (std::size_t nid = 0; nid < gr.nonterminals.size(); ++nid) {
    std::vector<std::size_t> rc;
    std::size_t nt_uses = 0;
    for (std::uint32_t rid : gr.rules_by_nt[nid]) {
      rc.push_back(gr.rules[rid].count);
      nt_uses += gr.rules[rid].count;
    }
    nt_h[nid] = detail::shannon_entropy_counts(rc);
    if (total_rule_uses > 0 && nt_uses > 0) {
      cond_h += (static_cast<double>(nt_uses) / static_cast<double>(total_rule_uses)) * nt_h[nid];
    }
  }
  fv.conditional_nt_entropy = std::max(0.0, cond_h);

  // Exact per-symbol derivation entropy rate and branching-process spectral radius.
  double step_h_sum = 0.0;
  for (const auto& st : tree.steps) {
    if (st.nonterminal_id < nt_h.size()) step_h_sum += nt_h[st.nonterminal_id];
  }
  fv.branching_entropy_rate = step_h_sum / static_cast<double>(t_steps);
  fv.branching_spectral_radius = detail::branching_spectral_radius_of(gr);

  // Exact MDL bits per node and compression ratio vs raw typed adjacency encoding.
  double grammar_bits = 0.0;
  for (const auto& r : gr.rules) grammar_bits += r.rule_mdl_bits;
  double deriv_bits = 0.0;
  for (const auto& st : tree.steps) {
    const double p = gr.rules[st.rule_id].probability;
    if (p > 0.0) deriv_bits += -detail::safe_log2(p);
  }
  const double total_mdl_bits = grammar_bits + deriv_bits;
  fv.mdl_bits_per_node = total_mdl_bits / static_cast<double>(n);
  const double raw_bits =
      static_cast<double>(n) * detail::safe_log2(static_cast<double>(std::max<std::size_t>(2, gr.type_vocab_size))) +
      static_cast<double>(m) * (2.0 * detail::safe_log2(static_cast<double>(std::max<std::size_t>(2, n))) +
                                detail::safe_log2(static_cast<double>(TypeLattice::kEdgeKindCount)));
  fv.mdl_compression_ratio = detail::safe_div(total_mdl_bits, std::max(1.0, raw_bits), 1.0);

  // KL divergence from degree- and type-matched configuration-model null grammar.
  if (opt.compute_null_kl && n >= 4 && m >= 2) {
    const TypedGraph g_null = detail::configuration_model_null(g, opt.seed ^ 0xA5A5A5A5ULL);
    InductionOptions null_opt{};
    null_opt.level = gr.level;
    null_opt.max_leaf_size = 5;
    const TypedHRGResult null_res = induce_typed_hrg(g_null, null_opt);
    const auto h_city = detail::rule_motif_signature_hist(gr);
    const auto h_null = detail::rule_motif_signature_hist(null_res.grammar);

    std::set<std::uint32_t> support;
    std::size_t tot_c = 0;
    std::size_t tot_n = 0;
    for (const auto& [k, v] : h_city) {
      support.insert(k);
      tot_c += v;
    }
    for (const auto& [k, v] : h_null) {
      support.insert(k);
      tot_n += v;
    }
    const double alpha = 0.5;
    const double S = static_cast<double>(std::max<std::size_t>(1, support.size()));
    double kl = 0.0;
    for (std::uint32_t key : support) {
      const double c_val = h_city.count(key) ? static_cast<double>(h_city.at(key)) : 0.0;
      const double n_val = h_null.count(key) ? static_cast<double>(h_null.at(key)) : 0.0;
      const double pc = (c_val + alpha) / (static_cast<double>(tot_c) + alpha * S);
      const double pn = (n_val + alpha) / (static_cast<double>(tot_n) + alpha * S);
      if (pc > 0.0 && pn > 0.0) {
        kl += pc * detail::safe_log2(pc / pn);
      }
    }
    fv.kl_div_from_null = std::max(0.0, kl);
  }

  // == Family 2: Syntax-Tree Geometry & Fractal Dimension ==
  const auto geom = detail::analyze_derivation_tree_geometry(tree);
  fv.syntax_tree_fractal_dim = geom.fractal_dim;
  fv.syntax_tree_fractal_r2 = geom.fractal_r2;
  fv.horton_strahler_ratio = geom.horton_strahler_ratio;
  fv.sackin_imbalance_norm = geom.sackin_imbalance_norm;
  fv.colless_imbalance_norm = geom.colless_imbalance_norm;
  fv.depth_size_exponent = geom.depth_size_exponent;

  // == Family 3: Rule-Spectrum & Urban Resilience Motifs ==
  if (rule_counts.size() >= 2) {
    std::sort(rule_counts.begin(), rule_counts.end(), std::greater<std::size_t>());
    std::vector<double> lx(rule_counts.size());
    std::vector<double> ly(rule_counts.size());
    for (std::size_t i = 0; i < rule_counts.size(); ++i) {
      lx[i] = std::log(static_cast<double>(i + 1));
      ly[i] = std::log(static_cast<double>(rule_counts[i]));
    }
    fv.zipf_slope = detail::ols_fit(lx, ly).slope;
  }

  std::size_t tri_uses = 0;
  std::size_t non_axiom_uses = 0;
  std::size_t dend_uses = 0;
  double rank_sum = 0.0;
  for (const auto& st : tree.steps) {
    const HRGRule& r = gr.rules[st.rule_id];
    if (r.has_cross_type_triad) ++tri_uses;
    if (st.parent_step != kNoStep) {
      ++non_axiom_uses;
      if (r.boundary_rank == 1) ++dend_uses;
      rank_sum += static_cast<double>(r.boundary_rank);
    }
  }
  fv.cross_type_triadic_rule_freq =
      static_cast<double>(tri_uses) / static_cast<double>(t_steps);
  fv.dendritic_cut_rule_fraction =
      non_axiom_uses > 0 ? static_cast<double>(dend_uses) / static_cast<double>(non_axiom_uses)
                         : 0.0;
  fv.mean_boundary_port_rank =
      non_axiom_uses > 0 ? rank_sum / static_cast<double>(non_axiom_uses) : 0.0;

  // Exact 2-edge-connected lifeline/civic redundancy rate via Tarjan bridges.
  {
    const auto is_bridge = detail::find_bridges(g);
    std::vector<std::size_t> non_bridge_deg(n, 0);
    for (std::size_t ei = 0; ei < m; ++ei) {
      if (!is_bridge[ei]) {
        ++non_bridge_deg[g.edges[ei].u];
        ++non_bridge_deg[g.edges[ei].v];
      }
    }
    std::size_t lc_total = 0;
    std::size_t lc_redundant = 0;
    for (std::size_t i = 0; i < n; ++i) {
      if (TypeLattice::is_lifeline_or_civic(g.nodes[i].type)) {
        ++lc_total;
        if (non_bridge_deg[i] >= 2) ++lc_redundant;
      }
    }
    fv.civic_lifeline_redundancy_rate =
        lc_total > 0 ? static_cast<double>(lc_redundant) / static_cast<double>(lc_total) : 0.0;
  }

  // Positive Forman-Ricci inter-cluster bridge density.
  if (induced.inter_cluster_edges > 0) {
    fv.positive_ricci_bridge_density =
        static_cast<double>(induced.positive_ricci_inter_cluster_edges) /
        static_cast<double>(induced.inter_cluster_edges);
  } else if (m > 0) {
    std::size_t pos = 0;
    for (std::size_t ei = 0; ei < m; ++ei) {
      if (edge_forman_ricci(g, ei) > 0.0) ++pos;
    }
    fv.positive_ricci_bridge_density = static_cast<double>(pos) / static_cast<double>(m);
  }

  // == Family 4: Cross-Level Ontological Entropy ==
  {
    const auto h1 = g.l1_histogram();
    std::vector<std::size_t> c1(h1.begin(), h1.end());
    fv.l1_shannon_entropy = detail::shannon_entropy_counts(c1);

    // Conditional entropies H(L2 | L1) and H(L3 | L2) averaged across leaf derivation modules.
    double w_l2_l1 = 0.0;
    double w_l3_l2 = 0.0;
    std::size_t leaf_node_total = 0;

    for (const auto& st : tree.steps) {
      if (!st.child_steps.empty() || st.orig_internal_ids.empty()) continue;
      const std::size_t sz = st.orig_internal_ids.size();
      std::map<std::uint8_t, std::map<std::uint16_t, std::size_t>> l1_to_l2;
      std::map<std::pair<std::uint8_t, std::uint16_t>, std::map<std::uint16_t, std::size_t>> l2_to_l3;
      std::map<std::uint8_t, std::size_t> l1_cnt;
      std::map<std::pair<std::uint8_t, std::uint16_t>, std::size_t> l2_cnt;

      for (std::size_t u : st.orig_internal_ids) {
        const NodeType& t = g.nodes[u].type;
        l1_cnt[t.l1]++;
        l1_to_l2[t.l1][t.l2]++;
        l2_cnt[{t.l1, t.l2}]++;
        l2_to_l3[{t.l1, t.l2}][t.l3]++;
      }
      double h21 = 0.0;
      for (const auto& [f1, cnt] : l1_cnt) {
        std::vector<std::size_t> sub;
        for (const auto& [k2, c2] : l1_to_l2[f1]) sub.push_back(c2);
        h21 += (static_cast<double>(cnt) / static_cast<double>(sz)) *
               detail::shannon_entropy_counts(sub);
      }
      double h32 = 0.0;
      for (const auto& [k12, cnt] : l2_cnt) {
        std::vector<std::size_t> sub;
        for (const auto& [k3, c3] : l2_to_l3[k12]) sub.push_back(c3);
        h32 += (static_cast<double>(cnt) / static_cast<double>(sz)) *
               detail::shannon_entropy_counts(sub);
      }
      w_l2_l1 += static_cast<double>(sz) * h21;
      w_l3_l2 += static_cast<double>(sz) * h32;
      leaf_node_total += sz;
    }
    if (leaf_node_total > 0) {
      fv.cond_entropy_l2_given_l1 = w_l2_l1 / static_cast<double>(leaf_node_total);
      fv.cond_entropy_l3_given_l2 = w_l3_l2 / static_cast<double>(leaf_node_total);
    }

    if (m > 0) {
      std::size_t cross = 0;
      for (const auto& e : g.edges) {
        if (g.nodes[e.u].type.l1 != g.nodes[e.v].type.l1) ++cross;
      }
      fv.cross_family_edge_mixing = static_cast<double>(cross) / static_cast<double>(m);
    }
  }

  // == Family 5: Derivation-Step Resilience Trajectories ==
  {
    // Evaluate percolation p_c and Buldyrev GMCC along depth-ordered derivation stages G_0 => ... => G_T.
    std::size_t max_depth = 0;
    for (const auto& st : tree.steps) max_depth = std::max(max_depth, st.depth);

    std::vector<std::size_t> stage_depths;
    const std::size_t max_st = std::max<std::size_t>(2, opt.max_trajectory_stages);
    if (max_depth + 1 <= max_st) {
      for (std::size_t d = 0; d <= max_depth; ++d) stage_depths.push_back(d);
    } else {
      for (std::size_t s = 0; s < max_st; ++s) {
        const std::size_t d = (s * max_depth) / (max_st - 1);
        if (stage_depths.empty() || stage_depths.back() != d) stage_depths.push_back(d);
      }
      if (stage_depths.back() != max_depth) stage_depths.push_back(max_depth);
    }

    std::vector<double> pc_traj;
    std::vector<double> gmcc_traj;
    pc_traj.reserve(stage_depths.size());
    gmcc_traj.reserve(stage_depths.size());

    const std::size_t stage_trials = std::max<std::size_t>(8, opt.mc_trials / 2);

    for (std::size_t s_idx = 0; s_idx < stage_depths.size(); ++s_idx) {
      const std::size_t d_lim = stage_depths[s_idx];
      if (d_lim == max_depth) {
        const auto pt = percolation_thresholds(g, opt.seed ^ 0x1111u, opt.mc_trials);
        const double gm_rand = gmcc_survival(g, 0.20, false, opt.seed ^ 0x2222u, opt.mc_trials);
        const double gm_targ = gmcc_survival(g, 0.20, true, opt.seed ^ 0x3333u, 1);
        pc_traj.push_back(pt.bond_pc);
        gmcc_traj.push_back(0.5 * (gm_rand + gm_targ));
      } else {
        // Build partial derivation graph G_{<= d_lim} induced on all nodes created at depth <= d_lim.
        std::vector<std::size_t> g2s(n, std::numeric_limits<std::size_t>::max());
        TypedGraph gs{};
        for (const auto& st : tree.steps) {
          if (st.depth > d_lim) continue;
          for (std::size_t u : st.orig_internal_ids) {
            if (u < n && g2s[u] == std::numeric_limits<std::size_t>::max()) {
              g2s[u] = gs.add_node(g.nodes[u].x, g.nodes[u].y, g.nodes[u].type, g.nodes[u].attr);
            }
          }
        }
        for (const auto& e : g.edges) {
          if (g2s[e.u] != std::numeric_limits<std::size_t>::max() &&
              g2s[e.v] != std::numeric_limits<std::size_t>::max()) {
            gs.add_edge(g2s[e.u], g2s[e.v], e.kind, e.weight);
          }
        }
        const auto pt = percolation_thresholds(gs, opt.seed ^ (0x1000u + s_idx), stage_trials);
        const double gm_rand = gmcc_survival(gs, 0.20, false, opt.seed ^ (0x2000u + s_idx), stage_trials);
        const double gm_targ = gmcc_survival(gs, 0.20, true, opt.seed ^ (0x3000u + s_idx), 1);
        pc_traj.push_back(pt.bond_pc);
        gmcc_traj.push_back(0.5 * (gm_rand + gm_targ));
      }
    }

    auto normalized_trapz = [](const std::vector<double>& y) noexcept -> double {
      if (y.empty()) return 0.0;
      if (y.size() == 1) return y[0];
      double area = 0.0;
      for (std::size_t i = 0; i + 1 < y.size(); ++i) {
        area += 0.5 * (y[i] + y[i + 1]);
      }
      return area / static_cast<double>(y.size() - 1);
    };

    fv.percolation_pc_final = pc_traj.back();
    fv.percolation_pc_auc = normalized_trapz(pc_traj);
    fv.gmcc_survival_final = gmcc_traj.back();
    fv.gmcc_survival_auc = normalized_trapz(gmcc_traj);

    fv.schneider_r_targeted = schneider_r_targeted(g);
    fv.schneider_r_random = schneider_r_random(g, opt.seed ^ 0x4444u, opt.mc_trials);
    fv.algebraic_connectivity_l2 = algebraic_connectivity_l2(g);
    fv.mean_forman_ricci = mean_forman_ricci(g);
    fv.lifeline_reachability_under_shock =
        lifeline_reachability_under_shock(g, 0.15, opt.seed ^ 0x5555u, opt.mc_trials);
  }

  return fv;
}

inline DerivationFeatureVector extract_derivation_features(
    const TypedGraph& g,
    InductionOptions ind_opt = {},
    FeatureOptions feat_opt = {}) {
  const TypedHRGResult induced = induce_typed_hrg(g, ind_opt);
  return extract_derivation_features(g, induced, feat_opt);
}

// ============================================================================
// 6. Procedural City Generation & Causal Rule Ablation (Section 3.6 Gated)
// ============================================================================

struct ProceduralOptions {
  std::uint64_t seed = 42;
  std::size_t target_nodes = 64;
  double bridge_boost = 0.0;
  double dendritic_penalty = 0.0;
  double lifeline_boost = 0.0;
  PurposeMode purpose = PurposeMode::PreventiveUrbanDesign;
  std::size_t max_depth = 16;
  bool ablate_positive_ricci_bridges = false;
};

struct ProceduralResult {
  FirewallVerdict firewall{};
  TypedGraph graph{};
  std::size_t rewrites = 0;
  std::size_t bridge_rules_applied = 0;
  std::size_t dendritic_rules_applied = 0;
  std::size_t lifeline_rules_applied = 0;
  bool truncated = false;
};

// Causal grammar-rule surgery: do(ablate_positive_ricci_bridges)(grammar).
// For each rule, removes redundant cycle-closing / multi-port bridge edges inside
// rule.terminal_edges while preserving single-path spanning connectivity so every
// internal component stays attached without redundant positive-Ricci loops.
inline TypedHRG ablate_grammar_bridges(const TypedHRG& grammar) {
  TypedHRG out = grammar;
  for (HRGRule& r : out.rules) {
    const std::size_t k = r.boundary_rank;
    const std::size_t m = r.internal_nodes.size();
    const std::size_t total_local = k + m;
    if (total_local == 0 || r.terminal_edges.empty()) continue;

    // Pre-union all external ports into one ancestor equivalence class so at most
    // ONE attachment bridge connects each internal connected component to external ports.
    detail::DisjointSet dsu(total_local);
    for (std::size_t i = 1; i < k; ++i) dsu.unite(0, i);

    std::vector<HRGEdge> kept;
    kept.reserve(r.terminal_edges.size());
    for (const auto& e : r.terminal_edges) {
      if (e.u < total_local && e.v < total_local && dsu.find(e.u) != dsu.find(e.v)) {
        dsu.unite(e.u, e.v);
        kept.push_back(e);
      }
    }
    r.terminal_edges = std::move(kept);
    r.has_positive_ricci_bridge = false;
    r.has_cross_type_triad = false;
    r.has_lifeline_redundancy = false;
    r.is_dendritic_cut_rule = true;
  }
  return out;
}

// Resilience-constrained procedural city generator via exponentially tilted TP-HRG
// stochastic derivation with exact boundary-port gluing and Section 3.6 Firewall gate.
inline ProceduralResult sample_resilient_city(const TypedHRG& grammar,
                                              const ProceduralOptions& opt = {}) {
  ProceduralResult out{};
  out.firewall = evaluate_urban_grammar_firewall(opt.purpose);
  if (!out.firewall.admitted) return out;
  if (grammar.nonterminals.empty() || grammar.rules.empty()) return out;

  const TypedHRG ablated_storage =
      opt.ablate_positive_ricci_bridges ? ablate_grammar_bridges(grammar) : TypedHRG{};
  const TypedHRG& gr = opt.ablate_positive_ricci_bridges ? ablated_storage : grammar;

  const std::size_t target_nodes = std::max<std::size_t>(4, opt.target_nodes);
  const std::size_t hard_cap = std::max<std::size_t>(target_nodes * 2, target_nodes + 32);
  const double b_bridge = detail::sanitize_finite(opt.bridge_boost, 0.0);
  const double b_dend = detail::sanitize_finite(opt.dendritic_penalty, 0.0);
  const double b_life = detail::sanitize_finite(opt.lifeline_boost, 0.0);
  const bool tilt_active =
      std::fabs(b_bridge) > 1e-12 || std::fabs(b_dend) > 1e-12 || std::fabs(b_life) > 1e-12;

  std::size_t total_rule_uses = 0;
  for (const auto& r : gr.rules) total_rule_uses += r.count;
  const double inv_total_uses =
      total_rule_uses > 0 ? 1.0 / static_cast<double>(total_rule_uses)
                          : 1.0 / static_cast<double>(gr.rules.size());

  auto tilt_factor = [&](const HRGRule& r) noexcept -> double {
    const double eta =
        b_bridge * (r.has_positive_ricci_bridge ? 1.0 : 0.0) +
        b_life * (r.has_lifeline_redundancy ? 1.0 : 0.0) -
        b_dend * (r.is_dendritic_cut_rule ? 1.0 : 0.0);
    return std::exp(std::clamp(eta, -10.0, 10.0));
  };

  struct PendingHyperedge {
    std::uint32_t nt_id = 0;
    std::vector<std::size_t> ext_nodes;
    std::size_t depth = 0;
  };

  std::vector<PendingHyperedge> queue;
  queue.push_back(PendingHyperedge{gr.axiom_nonterminal, {}, 0});
  std::size_t head = 0;

  calx::random::Stream rng(opt.seed, 0x5A171E50u,
                           static_cast<std::uint32_t>(target_nodes),
                           opt.ablate_positive_ricci_bridges ? 1u : 0u);

  while (head < queue.size()) {
    const PendingHyperedge cur = queue[head++];
    if (out.graph.node_count() >= hard_cap) {
      out.truncated = true;
      break;
    }

    const std::size_t avail_ports = cur.ext_nodes.size();
    const bool must_terminate =
        (out.graph.node_count() >= target_nodes) || (cur.depth >= opt.max_depth);
    const bool want_grow =
        !must_terminate &&
        (out.graph.node_count() + (queue.size() - head) * 3 < target_nodes);

    // Gather primary rules from exact LHS nonterminal.
    std::vector<std::pair<std::uint32_t, double>> cands;
    bool has_tag_contrast = false;
    bool first_b = false, first_d = false, first_l = false;
    bool saw_first = false;

    if (cur.nt_id < gr.rules_by_nt.size()) {
      for (std::uint32_t rid : gr.rules_by_nt[cur.nt_id]) {
        const HRGRule& r = gr.rules[rid];
        if (r.boundary_rank > avail_ports) continue;
        if (!saw_first) {
          first_b = r.has_positive_ricci_bridge;
          first_d = r.is_dendritic_cut_rule;
          first_l = r.has_lifeline_redundancy;
          saw_first = true;
        } else if (r.has_positive_ricci_bridge != first_b ||
                   r.is_dendritic_cut_rule != first_d ||
                   r.has_lifeline_redundancy != first_l) {
          has_tag_contrast = true;
        }
        cands.push_back({rid, std::max(1e-6, r.probability)});
      }
    }

    // If terminating, prefer terminal (leaf) rules when available.
    if (must_terminate) {
      std::vector<std::pair<std::uint32_t, double>> leaves;
      for (const auto& [rid, prob] : cands) {
        if (gr.rules[rid].child_hyperedges.empty()) leaves.push_back({rid, prob});
      }
      if (leaves.empty()) {
        for (const auto& r : gr.rules) {
          if (r.child_hyperedges.empty() && r.boundary_rank <= avail_ports &&
              (avail_ports == 0 || r.boundary_rank >= 1)) {
            leaves.push_back({r.id, std::max(1e-6, static_cast<double>(r.count) * inv_total_uses)});
          }
        }
      }
      if (!leaves.empty()) cands = std::move(leaves);
    } else if (want_grow) {
      // If all exact rules are leaves but target_nodes not yet reached, allow rank-compatible recursive rules.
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
          if (!r.child_hyperedges.empty() && r.boundary_rank <= avail_ports &&
              (avail_ports == 0 || r.boundary_rank >= 1)) {
            cands.push_back({r.id, 0.5 * std::max(1e-6, static_cast<double>(r.count) * inv_total_uses)});
          }
        }
      }
    }

    // Smooth rank-compatible backoff when causal tilting is active and exact NT lacks tag contrast.
    if (tilt_active && !has_tag_contrast && avail_ports >= 1) {
      std::set<std::uint32_t> existing;
      for (const auto& [rid, prob] : cands) {
        (void)prob;
        existing.insert(rid);
      }
      for (const auto& r : gr.rules) {
        if (existing.count(r.id)) continue;
        if (r.boundary_rank >= 1 && r.boundary_rank <= avail_ports) {
          if (must_terminate && !r.child_hyperedges.empty()) continue;
          const double gprob = std::max(1e-6, static_cast<double>(r.count) * inv_total_uses);
          cands.push_back({r.id, 0.35 * gprob});
        }
      }
    }

    if (cands.empty()) continue;

    // Apply exponential tilting and sample one production rule.
    std::vector<double> weights;
    weights.reserve(cands.size());
    double wsum = 0.0;
    for (const auto& [rid, base_p] : cands) {
      const double w = base_p * tilt_factor(gr.rules[rid]);
      weights.push_back(w);
      wsum += w;
    }
    std::size_t chosen_idx = cands.size() - 1;
    if (wsum > 0.0) {
      double u = rng.uniform() * wsum;
      for (std::size_t i = 0; i < weights.size(); ++i) {
        if (u <= weights[i]) {
          chosen_idx = i;
          break;
        }
        u -= weights[i];
      }
    }

    const HRGRule& rule = gr.rules[cands[chosen_idx].first];
    const Nonterminal& rnt = gr.nonterminals[rule.lhs_nonterminal];
    const std::size_t k = rule.boundary_rank;
    const std::size_t m = rule.internal_nodes.size();

    // Match rule's k external ports to host ext_nodes (exact projected type match first).
    std::vector<std::size_t> matched_ext(k, 0);
    std::vector<std::uint8_t> used_ext(avail_ports, 0);
    for (std::size_t p = 0; p < k; ++p) {
      std::size_t best_j = std::numeric_limits<std::size_t>::max();
      int best_score = -1;
      for (std::size_t j = 0; j < avail_ports; ++j) {
        if (used_ext[j]) continue;
        const NodeType ht = out.graph.nodes[cur.ext_nodes[j]].type.project_to_level(gr.level);
        int sc = 0;
        if (p < rnt.port_node_types.size() && ht == rnt.port_node_types[p]) sc = 2;
        else if (p < rnt.port_node_types.size() && ht.l1 == rnt.port_node_types[p].l1) sc = 1;
        if (sc > best_score) {
          best_score = sc;
          best_j = j;
        }
      }
      if (best_j == std::numeric_limits<std::size_t>::max()) best_j = 0;
      used_ext[best_j] = 1;
      matched_ext[p] = cur.ext_nodes[best_j];
    }

    // Place internal nodes around matched port centroid with small deterministic angular diversity.
    double cx = 0.0;
    double cy = 0.0;
    if (k > 0) {
      for (std::size_t gid : matched_ext) {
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
    for (std::size_t p = 0; p < k; ++p) local_to_global[p] = matched_ext[p];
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

    for (const auto& ch : rule.child_hyperedges) {
      PendingHyperedge pe{};
      pe.nt_id = ch.nonterminal_id;
      pe.depth = cur.depth + 1;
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
  }

  return out;
}

struct CohortSummary {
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
  double mean_nodes = 0.0;
  double mean_edges = 0.0;
};

struct CausalAblationReport {
  FirewallVerdict firewall{};
  CohortSummary baseline{};
  CohortSummary constructive_boost{};
  CohortSummary bridge_ablated{};

  // Constructive minus Bridge-Ablated causal deltas.
  double delta_r_targeted = 0.0;
  double delta_pc = 0.0;
  double delta_gmcc = 0.0;
  double delta_lifeline_reach = 0.0;

  // Constructive minus Baseline deltas.
  double delta_r_targeted_vs_base = 0.0;
  double delta_pc_vs_base = 0.0;
  double delta_gmcc_vs_base = 0.0;
  double delta_lifeline_reach_vs_base = 0.0;
};

// Causal rule ablation & constructive proceduralism experiment across matched seed cohorts:
// (a) Baseline empirical grammar,
// (b) Positive-Ricci / Redundant-Bridge & Lifeline constructive boost,
// (c) Bridge-Ablated / Dendritic-Boosted counterfactual.
inline CausalAblationReport run_causal_rule_ablation(
    const TypedHRG& grammar,
    std::uint64_t seed = 101,
    std::size_t n_samples = 12,
    std::size_t target_nodes = 0,
    PurposeMode purpose = PurposeMode::PreventiveUrbanDesign) {
  CausalAblationReport rep{};
  rep.firewall = evaluate_urban_grammar_firewall(purpose);
  if (!rep.firewall.admitted || n_samples == 0 || grammar.rules.empty()) return rep;

  const std::size_t tnodes =
      target_nodes > 0 ? target_nodes : std::max<std::size_t>(24, grammar.source_node_count);

  auto eval_cohort = [&](double bridge_boost,
                         double dend_penalty,
                         double life_boost,
                         bool ablate) -> CohortSummary {
    std::vector<double> r_targ;
    std::vector<double> r_rand;
    std::vector<double> pcs;
    std::vector<double> gmccs;
    std::vector<double> lreach;
    double sum_n = 0.0;
    double sum_e = 0.0;

    r_targ.reserve(n_samples);
    r_rand.reserve(n_samples);
    pcs.reserve(n_samples);
    gmccs.reserve(n_samples);
    lreach.reserve(n_samples);

    for (std::size_t s = 0; s < n_samples; ++s) {
      ProceduralOptions po{};
      po.seed = seed + s * 1009ULL;
      po.target_nodes = tnodes;
      po.bridge_boost = bridge_boost;
      po.dendritic_penalty = dend_penalty;
      po.lifeline_boost = life_boost;
      po.purpose = purpose;
      po.ablate_positive_ricci_bridges = ablate;

      const ProceduralResult pr = sample_resilient_city(grammar, po);
      const TypedGraph& cg = pr.graph;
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
    }

    CohortSummary cs{};
    std::tie(cs.schneider_r_targeted_mean, cs.schneider_r_targeted_std) = detail::mean_and_std(r_targ);
    std::tie(cs.schneider_r_random_mean, cs.schneider_r_random_std) = detail::mean_and_std(r_rand);
    std::tie(cs.percolation_pc_mean, cs.percolation_pc_std) = detail::mean_and_std(pcs);
    std::tie(cs.gmcc_survival_mean, cs.gmcc_survival_std) = detail::mean_and_std(gmccs);
    std::tie(cs.lifeline_reach_mean, cs.lifeline_reach_std) = detail::mean_and_std(lreach);
    cs.mean_nodes = sum_n / static_cast<double>(n_samples);
    cs.mean_edges = sum_e / static_cast<double>(n_samples);
    return cs;
  };

  rep.baseline = eval_cohort(0.0, 0.0, 0.0, false);
  rep.constructive_boost = eval_cohort(2.5, 2.5, 2.0, false);
  rep.bridge_ablated = eval_cohort(-2.5, -2.5, -2.0, true);

  rep.delta_r_targeted =
      rep.constructive_boost.schneider_r_targeted_mean - rep.bridge_ablated.schneider_r_targeted_mean;
  rep.delta_pc =
      rep.constructive_boost.percolation_pc_mean - rep.bridge_ablated.percolation_pc_mean;
  rep.delta_gmcc =
      rep.constructive_boost.gmcc_survival_mean - rep.bridge_ablated.gmcc_survival_mean;
  rep.delta_lifeline_reach =
      rep.constructive_boost.lifeline_reach_mean - rep.bridge_ablated.lifeline_reach_mean;

  rep.delta_r_targeted_vs_base =
      rep.constructive_boost.schneider_r_targeted_mean - rep.baseline.schneider_r_targeted_mean;
  rep.delta_pc_vs_base =
      rep.constructive_boost.percolation_pc_mean - rep.baseline.percolation_pc_mean;
  rep.delta_gmcc_vs_base =
      rep.constructive_boost.gmcc_survival_mean - rep.baseline.gmcc_survival_mean;
  rep.delta_lifeline_reach_vs_base =
      rep.constructive_boost.lifeline_reach_mean - rep.baseline.lifeline_reach_mean;

  return rep;
}

}  // namespace syntaxis::typed_hrg
