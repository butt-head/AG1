#ifndef __PROGTEST__
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <vector>

enum Point : size_t {};

struct Path {
  Point from, to;
  unsigned length;

  Path(size_t f, size_t t, unsigned l) : from{f}, to{t}, length{l} {}

  friend bool operator == (const Path& a, const Path& b) {
    return std::tie(a.from, a.to, a.length) == std::tie(b.from, b.to, b.length);
  }
  
  friend bool operator != (const Path& a, const Path& b) { return !(a == b); }
};

#endif
std::vector<Path> longest_track(size_t points, const std::vector<Path> &all_paths);
std::vector<Path> reconstruct_longest(const std::vector<int> &predecessors,
                                      const std::vector<int> &dist,
                                      int end, unsigned max_dist);

class Graph
{
public:
  Graph(size_t points, const std::vector<Path> &all_paths);
  size_t vertices() { return _vertices; }
  void print(bool with_weights = true) const;
  void print_info() const;

  std::pair<int, int> topsort_longest_path(std::vector<int> &predecessors,
                                           std::vector<int> &dist);

private:
  int _vertices;
  std::vector<std::vector<Path>> _edges;
  std::vector<Path> _longest;

  int NO_VERTEX = -1;
};
/*--------------------------------------------------------------------------------------*/

Graph::Graph(size_t points, const std::vector<Path> &all_paths)
    : _vertices(points),
      _edges(points)
{

  for (const Path &path : all_paths)
  {
    size_t from = static_cast<size_t>(path.from);
    _edges[from].push_back(path);
  }
}

void Graph::print(bool with_weights) const
{
  for (size_t i = 0; i < _edges.size(); ++i)
  {
    std::cout << "fr " << i << ": ";
    for (const Path &path : _edges[i])
    {
      std::cout << "" << path.to << " ";

      if (with_weights)
        std::cout << "(" << path.length << ") ";
    }
    std::cout << std::endl;
  }
}

void Graph::print_info() const
{
  std::cout << "Vertices: " << _vertices << std::endl;

  std::cout << std::endl;

  std::cout << "Edges:\n";
  print();

  std::cout << "Longest Path: ";
  for (const Path &path : _longest)
  {
    std::cout << path.from << " -> " << path.to << " (" << path.length << ") ";
  }
  std::cout << std::endl;
}

/*--------------------------------------------------------------------------------------*/
// finds longest path length in DAG by topsorting, inits list of predecessors on longest path
std::pair<int, int> Graph::topsort_longest_path(std::vector<int> &predecessors,
                                   std::vector<int> &dist)
{

  int max_dist = -1, n_processed = 0, endpoint = NO_VERTEX;
  std::vector<size_t> delta(vertices(), 0); // vector of incoming edges
  std::deque<int> q;

  // count incoming edges - increment delta
  for (auto adj_edges : _edges)
    for (auto edge : adj_edges)
      delta[edge.to]++;

  // enque vertices without incoming edges
  for (int v = 0; v < (int)delta.size(); v++)
  {
    if (delta[v] == 0)
      q.push_back(v);
  }

  endpoint = q.front(); //
  while (!q.empty())
  {
    int u = q.front(); // pop vertex from queue
    q.pop_front();

    for (auto e : _edges[u])
    {

      if (dist[e.to] < dist[e.from] + (int)e.length) // update distance
      {
        dist[e.to] = dist[e.from] + e.length;
        predecessors[e.to] = e.from;
      }

      if (dist[e.to] > max_dist) // update global max dist and predecessors
      {
        max_dist = dist[e.to];
        endpoint = e.to;
      }

      delta[e.to]--; // decrement incoming edges

      if (delta[e.to] == 0) // enqueue
        q.push_back(e.to);
    }
    n_processed++;
  }

  if (n_processed != _vertices)
    std::cout << "Graph is not DAG.!" << std::endl;

  return std::make_pair(max_dist, endpoint);
}
/*--------------------------------------------------------------------------------------*/
// returns longest path in DAG find by topsorting
std::vector<Path> longest_track(size_t points, const std::vector<Path> &all_paths)
{
  Graph g(points, all_paths);

  std::vector<int> predecessors(g.vertices(), -1);
  std::vector<int> dist(g.vertices(), 0);

  auto it = g.topsort_longest_path(predecessors, dist);
  int max_dist = it.first, endpoint = it.second;

  std::vector<Path> longest = reconstruct_longest(predecessors, dist, endpoint, max_dist);

  return longest;
}
/*--------------------------------------------------------------------------------------*/
std::vector<Path> reconstruct_longest(const std::vector<int> &predecessors,
                                      const std::vector<int> &dist,
                                      int end, unsigned max_dist)
{
  int v = end;
  int u = predecessors[v];
  unsigned last_dist = max_dist;
  int dist_pred = dist[u];
  std::vector<Path> longest;

  while (u != -1)
  {
    Path p = Path(u, v, last_dist - dist_pred);
    longest.insert(longest.begin(), p);
    v = u;
    u = predecessors[v];

    last_dist = dist_pred;

    if (u != -1)
      dist_pred = dist[u];
  }

  return longest;
}
/*--------------------------------------------------------------------------------------*/

#ifndef __PROGTEST__


struct Test {
  unsigned longest_track;
  size_t points;
  std::vector<Path> all_paths;
};

inline const Test TESTS[] = {
    // THESE TESTS CAN CAUSE SEGFAULTS ETC..
    // // // {2, 2, {  {0,1,2}, {0,2,3}  } },   // ind out of range
    // {37, INT32_MAX, {  {INT32_MAX-1,INT32_MAX-2,37},   } },  //
    // duplicate vertices
    // {3, 3, {  {0,1,2}, {2,2,3}  } },   // non-zero to itself - segfault
    // {3, 3, {  {0,1,2}, {2,2,0}  } },   // zero to itself - segfauls
    // {0, 0, {  } },                     // empty graph -segfaults
    // {0, 5, {  {0,1,1},  {1,2,2}, {2,3,3}, {3,4,4}, {4,0,1}  } },     // circle returns 0 - segfaults
    // {0, 5, {  {1,0,1},  {2,1,2}, {3,2,3}, {4,3,4}, {0,4,1}  } },     // circle returns 0  segfaults

    // almost cycle
    {5, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 2}, {5, 0, 2}, {3, 5, 3}}}, // cycle with /
    {4, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 2}, {5, 0, 1}, {3, 5, 2}}},

    {4, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 2}, {5, 0, 1}}},
    {4, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 2}}},

    {4, 6, {{3, 2, 1}, {3, 4, 2}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 1}}},
    {4, 6, {{3, 2, 2}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 1}}},

    {4, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 2}, {2, 1, 1}, {1, 0, 1}, {5, 0, 1}}},
    {4, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 2}, {1, 0, 1}, {5, 0, 1}}},

    {9, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 7}, {5, 0, 1}}},
    {9, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 7}}},
    {9, 6, {{3, 2, 1}, {3, 4, 7}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 1}}},
    {9, 6, {{3, 2, 7}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 1}}},
    {9, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 7}, {2, 1, 1}, {1, 0, 1}, {5, 0, 1}}},
    {9, 6, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 7}, {1, 0, 1}, {5, 0, 1}}},

    {4, 8, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 2}, {5, 0, 1}}},
    {4, 8, {{3, 2, 1}, {3, 4, 1}, {4, 5, 1}, {2, 1, 1}, {1, 0, 1}, {5, 0, 2}}},

    // {0, 1, {{}} },    // graph with 1 int and no neighbours
    {3, 3, {{0, 1, 2}, {0, 2, 3}}}, //
    {5, 3, {{0, 1, 2}, {1, 2, 3}}},
    {3, 2, {{0, 1, 3}}},
    {13, 5, {{3, 2, 10}, {3, 0, 9}, {0, 2, 3}, {2, 4, 1}}},
    {11, 5, {{3, 2, 10}, {3, 1, 4}, {1, 2, 3}, {2, 4, 1}}},
    {16, 8, {{3, 2, 10}, {3, 1, 1}, {1, 2, 3}, {1, 4, 15}}},
    {16, 1000, {{3, 2, 10}, {3, 1, 1}, {1, 2, 3}, {1, 4, 15}}},
    {13, 5, {{3, 2, 10}, {3, 0, 9}, {0, 2, 3}, {2, 4, 1}}},
    {11, 5, {{3, 2, 10}, {3, 1, 4}, {1, 2, 3}, {2, 4, 1}}},
    {16, 8, {{3, 2, 10}, {3, 1, 1}, {1, 2, 3}, {1, 4, 15}}},
    // my tests

    {14, 5, {{3, 2, 10}, {3, 0, 9}, {0, 2, 3}, {2, 4, 1}, {1, 3, 1}}},  // same as G[0] with added (1, 3, 1) - prepended it top order
    {14, 5, {{0, 2, 3}, {3, 0, 9}, {1, 3, 1}, {3, 2, 10}, {2, 4, 1}}},  // shuffled
    {28, 5, {{3, 2, 10}, {3, 0, 9}, {0, 2, 3}, {2, 4, 1}, {1, 3, 15}}}, // same as G[0] with added (1, 3, 15) - prepended it top order
    {15, 5, {{3, 2, 10}, {3, 0, 9}, {0, 2, 3}, {2, 4, 1}, {1, 4, 15}}}, // heaviest just one edge {1, 4, 15}

    {10, 5, {{0, 1, 1}, {1, 2, 2}, {2, 3, 3}, {3, 4, 4}}},            // G[9]
    {12, 5, {{1, 3, 7}, {0, 1, 1}, {1, 2, 2}, {2, 3, 3}, {3, 4, 4}}}, // G[9] with {1,3,7}

    {10, 7, {{6, 5, 3}, {5, 4, 1}, {6, 4, 2}, {4, 0, 3}, {4, 2, 1}, {2, 3, 3}, {0, 1, 2}, {1, 3, 1}}}, // from YT video https://www.youtube.com/watch?v=ZUFQfFaU-8U&t=1178s&ab_channel=takeUforward
    {11, 7, {{0, 1, 2}, {0, 4, 1}, {4, 5, 4}, {4, 2, 2}, {1, 2, 3}, {2, 3, 6}, {5, 3, 1}}},            //   https://takeuforward.org/data-structure/shortest-path-in-directed-acyclic-graph-topological-sort-g-27/
    {10, 7, {{0, 4, 2}, {0, 5, 3}, {5, 4, 1}, {4, 6, 3}, {4, 2, 1}, {6, 1, 2}, {2, 3, 3}, {1, 3, 1}}},

    {13, 7, {{3, 2, 10}, {3, 0, 9}, {0, 2, 3}, {2, 4, 1}}}, // added some extra vertices
    {11, 12, {{3, 2, 10}, {3, 1, 4}, {1, 2, 3}, {2, 4, 1}}},
    {16, 5, {{3, 2, 10}, {3, 1, 1}, {1, 2, 3}, {1, 4, 15}}},

    {4, 5, {{0, 1, 1}, {1, 2, 2}, {4, 3, 4}}}, // two components
    {3, 5, {{0, 1, 1}, {1, 2, 2}, {4, 3, 2}}},

    // reversed edges of the graphs above
    {13, 5, {{2, 3, 10}, {0, 3, 9}, {2, 0, 3}, {4, 2, 1}}},
    {11, 5, {{2, 3, 10}, {1, 3, 4}, {2, 1, 3}, {4, 2, 1}}},
    {16, 8, {{2, 3, 10}, {1, 3, 1}, {2, 1, 3}, {4, 1, 15}}},

    {14, 5, {{2, 3, 10}, {0, 3, 9}, {2, 0, 3}, {4, 2, 1}, {3, 1, 1}}},  // same as G[0] with added (1, 3, 1) - prepended it top order
    {14, 5, {{2, 0, 3}, {0, 3, 9}, {3, 1, 1}, {2, 3, 10}, {4, 2, 1}}},  // shuffled
    {28, 5, {{2, 3, 10}, {0, 3, 9}, {2, 0, 3}, {4, 2, 1}, {3, 1, 15}}}, // same as G[0] with added (1, 3, 15) - prepended it top order
    {15, 5, {{2, 3, 10}, {0, 3, 9}, {2, 0, 3}, {4, 2, 1}, {4, 1, 15}}}, // heaviest just one edge {1, 4, 15}

    {10, 5, {{1, 0, 1}, {2, 1, 2}, {3, 2, 3}, {4, 3, 4}}},            // G[9]
    {12, 5, {{3, 1, 7}, {1, 0, 1}, {2, 1, 2}, {3, 2, 3}, {4, 3, 4}}}, // G[9] with {1,3,7}

    // DIFFERENT
    {7, 7, {{0, 1, 1}, {0, 2, 3}, {0, 3, 2}, {0, 3, 3}, {0, 4, 1}, {5, 0, 2}, {3, 6, 2}, {2, 6, 1}}},
    {5, 6, {{0, 1, 1}, {0, 2, 3}, {0, 3, 2}, {0, 3, 3}, {0, 4, 1}, {5, 0, 2}}}, // G[12] dest same number of inc. edge
    {3, 5, {{0, 1, 1}, {0, 2, 3}, {0, 3, 2}, {0, 3, 3}, {0, 4, 1}}},            // G[12] dest same number of inc. edge
    {3, 5, {{0, 1, 2}, {0, 1, 3}}},                                             // duplicate edges
};

#define CHECK(cond, ...) do { \
    if (cond) break; \
    printf("Fail: " __VA_ARGS__); \
    printf("\n"); \
    return false; \
  } while (0)

bool run_test(const Test& t) {
  auto sol = longest_track(t.points, t.all_paths);

  unsigned length = 0;
  for (auto [ _, __, l ] : sol) length += l;

  CHECK(t.longest_track == length,
    "Wrong length: got %u but expected %u", length, t.longest_track);

  for (size_t i = 0; i < sol.size(); i++) {
    CHECK(std::count(t.all_paths.begin(), t.all_paths.end(), sol[i]),
      "Solution contains non-existent path: %zu -> %zu (%u)",
      sol[i].from, sol[i].to, sol[i].length);

    if (i > 0) CHECK(sol[i].from == sol[i-1].to,
      "Paths are not consecutive: %zu != %zu", sol[i-1].to, sol[i].from);
  }

  return true;
}
#undef CHECK

int main() 
{
  int ok = 0, fail = 0;

  for (auto&& t : TESTS) (run_test(t) ? ok : fail)++;
  
  if (!fail) printf("Passed all %i tests!\n", ok);
  else printf("Failed %u of %u tests.\n", fail, fail + ok);
}

#endif


