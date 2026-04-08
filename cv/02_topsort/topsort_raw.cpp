/*
 * # TopSort
 *
 * Your task is to implement the function `std::pair<bool, std::vector<Vertex>>
 * topsort(const Graph& G)`. It should return either
 *
 * - `true` and a list of all vertices of `G` in a topological order or
 * - `false` and a list of vertices that form a cycle (there must be an
 *   edge from the last to the first vertex).
 *
 * The class `Graph` represents a directed graph. Important methods are:
 *
 * - `vertices()`: The number of vertices.
 * - `operator[](Vertex v)`: A list of successors of `v`. Vertices are integers starting with 0.
 * - Methods `begin()` and `end()` allow iteration over all vertices and
 *   using `Graph` in range-for like `for (Vertex v : G) ...`.
 * - `reversed()`: Returns a new graph created by flipping the direction of all edges.
 *
 * The time limit is 5 seconds for the small and 3 seconds for the large
 * test.
 *
 */

#ifndef __PROGTEST__
#include <cassert>
#include <cstdarg>
#include <iomanip>
#include <cstdint>
#include <iostream>
#include <memory>
#include <limits>
#include <optional>
#include <array>
#include <algorithm>
#include <vector>
#include <deque>
#include <queue>
#include <random>
#include <type_traits>

/*######################################################################################*/

struct TestFailed : std::runtime_error {
    using std::runtime_error::runtime_error;
};

std::string fmt(const char *f, ...) {
  va_list args1;
  va_list args2;
  va_start(args1, f);
  va_copy(args2, args1);

  std::string buf(vsnprintf(nullptr, 0, f, args1), '\0');
  va_end(args1);

  vsnprintf(buf.data(), buf.size() + 1, f, args2);
  va_end(args2);

  return buf;
}


/*--------------------------------------------------------------------------------------*/
#define CHECK(succ, ...) do { \
    if (!(succ)) throw TestFailed(fmt(__VA_ARGS__)); \
  } while (0)

/*######################################################################################*/

enum Vertex : size_t {
    NO_VERTEX = -size_t(1),
    ROOT = -size_t(2)
};

/*######################################################################################*/

struct Graph {
    Graph() : Graph(0) {}
    explicit Graph(size_t vertices) : _adj(vertices) {}
    Graph(const std::vector<std::vector<size_t>>& adj) : Graph(adj.size()) {
      for (size_t i = 0; i < adj.size(); i++)
        for (size_t v : adj[i]) add_edge(Vertex{i}, Vertex{v});
    }

    size_t vertices() const { return _adj.size(); }

    void add_edge(Vertex u, Vertex v) {
      _adj[u].push_back(v);
    }

    const std::vector<Vertex>& operator [] (Vertex v) const {
      CHECK(size_t(v) < _adj.size(),
            "Graph: index %zu out of range [0..%zu).", size_t(v), _adj.size());
      return _adj[v];
    }

    Graph reversed() const {
      Graph ret(vertices());
      for (Vertex v : *this) for (Vertex w : operator[](v))
          ret.add_edge(w, v);
      return ret;
    }

    struct Iterator {
        Iterator() = default;

        Iterator& operator ++ () { _v++; return *this; }
        Vertex operator * () const { return Vertex{_v}; }

        friend bool operator == (Iterator a, Iterator b) { return a._v == b._v; }
        friend bool operator != (Iterator a, Iterator b) { return !(a == b); }

      private:
        friend struct Graph;
        Iterator(size_t v) : _v(v) {}

        size_t _v = NO_VERTEX;
    };

    // my func
    void print(std::ostream& out) const
    {
      out << "N. of vertices: " << vertices() << "\n";
      for (Vertex v : *this)
      {
        out << "v" << size_t(v) << ": ";
        for (Vertex w : operator[](v))
        {
          out << size_t(w) << " ";
        }
        out << "\n";
      }
    }

    Iterator begin() const { return { 0 }; }
    Iterator end() const { return { vertices() }; }

  private:
    std::vector<std::vector<Vertex>> _adj;
};

std::ostream& operator << (std::ostream& out, const Graph& G) {
  out << "{{ ";
  for (Vertex v : G) {
    out << "{";
    for (Vertex w : G[v]) out << w << ",";
    out << "}, ";
  }
  return out << "}}";
}

#endif


/*--------------------------------------------------------------------------------------*/
bool dfsVertex(const Vertex & u, const Graph& G, 
               std::vector<bool> & visit, std::vector<bool> & path_visit, std::vector<Vertex> & aux
               )
{
  
  visit[u] = true;
  path_visit[u] = true;
  // std::cout << u << std::endl;
  aux.push_back(u);


  // for (Vertex v: G)
  //   std::cout << visit[v] << ' ';
  // std::cout << std::endl;

  // for (Vertex v: G)
  //   std::cout << path_visit[v] << ' ';
  // std::cout << std::endl;
  // std::cout << std::endl;


  for (Vertex v: G[u])
  {
    if (!visit[v])
    {
      // std::cout << "not visit" << std::endl;
      if (dfsVertex(v, G, visit, path_visit, aux)== true)
      {
        // std::cout << v << std::endl;
        // std::cout << "dfsVertex" << std::endl;
        return true;
      }
    }
    else if (path_visit[v])
    {
      // std::cout << v << std::endl;
      // std::cout << "path_visit" << std::endl;
      return true;
    }
    
  }


  // std::cout << "aux: ";
  // for (size_t i = 0; i < aux.size(); i++)
  //    std::cout << aux[i] << ' ';
  // std::cout << std::endl;


  // for(Vertex v: G[u])
  // {
  //   if (!visit[u])
  // }

  // std::cout << "false" << std::endl;
  path_visit[u] = false;
  // aux.clear();
  aux.erase(std::remove(aux.begin(), aux.end(), u), aux.end());
  return false;
}

/*--------------------------------------------------------------------------------------*/
// std::vector<Vertex> construct_cycle_from_path(const Vertex & u,  Graph& G, std::vector<bool> & path_visit)
// {}
/*--------------------------------------------------------------------------------------*/
std::vector<Vertex> get_cycle(const Graph& G)
{
  std::vector<bool> visit     (G.vertices(), false);
  std::vector<bool> path_visit(G.vertices(), false);
  std::vector<bool> have_seen(G.vertices(), false);
  std::vector<Vertex> aux;
  std::vector<Vertex> cycle;
  bool is_cyclic = false;


  for(Vertex v: G)
  {
    
    if (!visit[v])
      if (dfsVertex(v, G, visit, path_visit, aux) == true )
      {
        // return;
        is_cyclic = true;
        break;
      }
      // else
      // {
      //   aux.clear();
      // }

    // for (Vertex v: G)
    //   std::cout << visit[v] << ' ';
    // std::cout << std::endl;

    // for (Vertex v: G)
    //   std::cout << path_visit[v] << ' ';
    // std::cout << std::endl;
    // std::cout << std::endl;

    // aux.clear();

  } 


    // printing visited and path-visited vertices
    // for (Vertex v: G)
    //   std::cout << visit[v] << ' ';
    // std::cout << std::endl;

    // for (Vertex v: G)
    //   std::cout << path_visit[v] << ' ';
    // std::cout << std::endl;
    // std::cout << std::endl;


  // Vertex last = cycle.back();

  // std::cout << "last: " << last << std::endl; 

  // for(size_t i = 0; i<cycle.size(); i++)
  // {

  //   std::cout << "u: " << cycle[i] << std::endl; 

  //   auto it = std::find(G[last].begin(), G[last].end(), cycle[i]);


  //   // if (it == G[last].end())
  //   //   cycle.erase(cycle.begin());


  //   if (it != G[last].end())
  //     break;
  //   else
  //     cycle.erase(cycle.begin());

  // }


  // if(is_cyclic)
  // {
    
  //   Vertex tmp;

  //   // find start 
  //   for(Vertex u: G)
  //     if (path_visit[u]==true)
  //     {
  //       tmp=u;
  //       have_seen[u] = true;
  //       cycle.push_back(u);
  //       break;
  //     }
    
  //   while ( true )
  //   {
  //     for(Vertex v: G[tmp])
  //     {
  //       if (path_visit[v]==true)
  //       {
  //         have_seen[v] = true;
  //         cycle.push_back(v);
  //         tmp = v;
  //         break;
  //       }
  //     }

  //     if (have_seen[tmp])
  //       break;
  //   }
  // }


  // for (size_t i=0; i < aux.size(); i++)
  //   std::cout << aux[i] << ' ' ;
  // std::cout << std::endl;

  // for (int i=aux.size()-1; i >=0; --i)
  //   std::cout << aux[i] << ' ' ;
  // std::cout << std::endl;



  // Vertex u = aux.back();
  // cycle.push_back(u);


  // for (int i=aux.size()-2; i >= -1; i--)
  // {
  //   // std::cout << aux[i] << ' ' ;
  //   std::cout << u << std::endl ;
  //   // std::cout << aux[i-1] << ' ' ;

  //   for (auto it: G[u])
  //   {
  //     std::cout << ":" << it << std::endl;
  //   }

  //   // auto it = std::find(G[u].begin(), G[u].end(), aux[i]);
  //   // std::cout << "*it: " << *it] << std::endl ;
  //   // if (it != G[u].end())
  //   //   cycle.push_back(aux[i]);
  //   // //   continue;

  //   // u = *it;
  //   u = aux[i];

  // }
  // std::cout << std::endl;

  // if(is_cyclic)
  //   for(Vertex u: G)
  //     if (path_visit[u]==true)
  //       cycle.push_back(u);

  // cycle = aux;

  // // finding first elem of the cycle and appending rest of aux to cycle
  // Vertex first = aux[0];
  // Vertex last  = aux[aux.size()-1];
  // bool append = false;

  // for (size_t i=0; i < aux.size(); i++)
  // {
  //   std::cout << ":"<< aux[i] << ' ' ;

  //   auto it = std::find(G[last].begin(), G[last].end(), first);
  //   if (it != G[last].end())
  //   {
  //     append = true;
  //   }
  //   else
  //    first = aux[i]; 

  //    if (append)
  //     cycle.push_back(aux[i]);
  // }
  // std::cout << std::endl;


  if (is_cyclic)
  {
    // finding first elem of the cycle and appending rest of aux to cycle
    Vertex first = aux[0];
    Vertex last  = aux[aux.size()-1];
    bool append = false;

    // std::cout << "first: "<< first << std::endl;
    // std::cout << "last: "<< last << std::endl;

    // for (Vertex w : G[last])
    //   std::cout << w << std::endl;


    // iterates from first vertex in aux vector to last
    for (size_t i=0; i < aux.size(); i++)
    {
      // std::cout << ":"<< aux[i] << ' ' ;
      first = aux[i]; 

      auto it = std::find(G[last].begin(), G[last].end(), first);
      // std::cout << (it != G[last].end()) << std::endl;
      if (it != G[last].end())
        append = true;

       if (append)
        cycle.push_back(aux[i]);
    }
  }

  // std::cout << std::endl;

  // std::cout << "aux: ";
  // for (size_t i = 0; i < aux.size(); i++)
  //    std::cout << aux[i] << ' ';
  // std::cout << std::endl;


  // if(is_cyclic)
  //   for(Vertex u: G)
  //   {
  //     if (path_visit[u]==true)
  //     {
  //       cycle.push_back(u);
  //       have_seen[u]=true;

  //       for(Vertex v: G[u])
  //       {
  //         if ( (path_visit[v]==true) && (!have_seen[v]) )
  //         {
  //           cycle.push_back(v);
  //           have_seen[v]=true;
  //         }

  //       }
      
  //     }
  //   }




  // cycle.push_back(cycle.front());

  // std::cout << "is_cyclic: " << is_cyclic << std::endl;
  
  return cycle;
}
/*--------------------------------------------------------------------------------------*/
// Returns either true and a topological order or false and a cycle
std::pair<bool, std::vector<Vertex>> topsort(const Graph& G)
{
  std::queue<Vertex> q;                       // queue
  std::vector<int> delta(G.vertices(), 0);    // array of incoming edges' counts
  std::vector<Vertex> sorted;                 // array of topsorted vertices 

  // count incoming edges - increment delta
  for (Vertex u : G) 
    for (Vertex v : G[u])
      delta[v]++;

  // enque edge with zero delta
  for (Vertex z : G)
    if ( delta[z]==0 )
      q.push(z); 

  // topsort
  Vertex z;
  while (!q.empty())
  {
    z = q.front();
    q.pop();
    sorted.push_back(z);

    for (Vertex w : G[z])
    {
      delta[w]--;
      if (delta[w]==0)
        q.push(w);
    }
  }

  // // print sorted
  // std::cout << "sorted:  " <<  (sorted.size()==G.vertices()) << std::endl;
  // for (size_t i = 0; i < sorted.size(); i++)
  //   std::cout << sorted[i] << " ";
  // std::cout << std::endl;

  bool is_dag = (sorted.size()==G.vertices());

  // find cycle if G is not DAG using DFS -  after https://www.youtube.com/watch?v=9twcmtQj4DU
  if (!is_dag)
  {
    // std::cout << G << std::endl;
    std::vector<Vertex> cycle = get_cycle(G);

    // std::cout << "cyc: ";
    // for (size_t i = 0; i < cycle.size(); i++)
    //   std::cout << cycle[i] << ' ';
    // std::cout << std::endl;

    return {is_dag, cycle};
  }

  // std::pair<bool, std::vector<Vertex>> ret = std::make_pair(sorted.size()==G.vertices(), sorted);
  return {is_dag, sorted};

}

/*--------------------------------------------------------------------------------------*/


#ifndef __PROGTEST__

const Graph SMALL_DAGS[] = {
{{ {1}, {2}, {3}, {4}, {} }},
{{ {1}, {2, 4}, {3}, {4}, {}, {} }},
{{ {1}, {2, 5}, {3}, {4}, {}, {} }},
};

const Graph SMALL_CYCLIC[] = {
{{ {1}, {2}, {3}, {4}, {0} }},
{{ {1}, {2, 5}, {3}, {4}, {0}, {4} }},
};

/*######################################################################################*/

struct RandomGraphGenerator {
    RandomGraphGenerator(uint32_t seed) : my_rand(seed) {}

    uint32_t num(uint32_t max) { return my_rand() % max; }
    Vertex vertex(const Graph& G) { return Vertex{num(G.vertices())}; }

    Graph graph1(uint32_t s, size_t edges) {
      Graph G(s);
      double rev_chance = 1.2 / edges;

      while (edges--) {
        auto u = vertex(G);
        auto v = vertex(G);
        if (u == v) continue;
        if (u < v) std::swap(u, v);
        if (num(1'000'000'000) <= rev_chance * 1'000'000'000) std::swap(u, v);
        G.add_edge(u, v);
      }

      return G;
    }

    Graph graph2(uint32_t s, double density) {
      Graph G(s);
      double rev_chance = 0.8 / (s*s/2);

      for (Vertex u : G) for (Vertex v : G) {
          if (u < v) {
            if (num(1'000'000'000) < 1'000'000'000*density) G.add_edge(u, v);
          } else {
            if (num(1'000'000'000) < 1'000'000'000*rev_chance) G.add_edge(u, v);
          }
        }

      return G;
    }

    Graph cycle(uint32_t n) {
      Graph G(n);
      for (uint32_t i = 0; i < n; i++)
        G.add_edge(Vertex{i}, Vertex{(i + 1) % n});
      return G;
    }

  private:
    std::mt19937 my_rand;
};


void verify_toporder(const Graph& G, const std::vector<Vertex>& order) {
  CHECK(order.size() == G.vertices(),
        "Top order has %zu vertices but the graph has %zu vertices.",
        order.size(), G.vertices()
  );

  std::vector<size_t> index(G.vertices());
  for (size_t i = 0; i < order.size(); i++) index[order[i]] = i;

  for (Vertex v : G) for (Vertex w : G[v]) CHECK(index[v] < index[w],
                                                 "Edge %zu --> %zu goes backwards.", size_t(v), size_t(w));
}

void verify_cycle(const Graph& G, const std::vector<Vertex>& cycle) {
  auto has_edge_to = [&](Vertex u, Vertex v) {
    for (Vertex w : G[u]) if (w == v) return true;
    return false;
    };

  CHECK(cycle.size(), "Cycle has length zero.");
  CHECK(has_edge_to(cycle.back(), cycle.front()),
        "Missing edge from last (%zu) to first vertex (%zu).",
        size_t(cycle.back()), size_t(cycle.front())
  );

  for (size_t i = 1; i < cycle.size(); i++) CHECK(has_edge_to(cycle[i-1], cycle[i]),
                                                  "Missing edge from vertex %zu to vertex %zu.", size_t(cycle[i-1]), size_t(cycle[i]));
}

void test_topsort_inner(const Graph& G) {
  auto [ is_dag, data ] = topsort(G);
  // std::cout << is_dag;

  std::vector<bool> seen(G.vertices(), false);
  for (Vertex v : data) {
    CHECK(v < G.vertices(),
          "Vertex %zu >= # of vertices == %zu.", size_t(v), G.vertices());

    CHECK(!seen[v], "Vertex %zu is repeated.", size_t(v));
    seen[v] = true;
  }

  if (is_dag) verify_toporder(G, data);
  else verify_cycle(G, data);
}

void test_topsort(const Graph& G) {
  try {
    test_topsort_inner(G);
  } catch (const TestFailed& e) {
    std::cout << "Test failed: G = " << G << "\n"
              << e.what() << std::endl;
    throw;
  }
}


void run_tests() {
  std::cout << "Small DAGs..." << std::endl;
  RandomGraphGenerator rgg(53323);
  for (const Graph& G : SMALL_DAGS) test_topsort(G);

  std::cout << "Small cyclic graphs..." << std::endl;
  for (const Graph& G : SMALL_CYCLIC) test_topsort(G);

  std::cout << "Small random graphs..." << std::endl;
  for (size_t i = 0; i < 30; i++) {
    // std::cout << "i = " << i << std::endl;
    Graph G = rgg.graph1(20 + i, 14 + i);
    test_topsort(G);
  }
  for (size_t i = 0; i < 30; i++) {
    Graph G = rgg.graph2(10 + i, 0.7);
    test_topsort(G);
  }

  std::cout << "Big random graphs..." << std::endl;
  for (size_t i = 0; i < 100; i++) {
    Graph G = rgg.graph1(11'000 + 50*i, 50'000 + 50*i);
    test_topsort(G);
  }
  for (size_t i = 0; i < 20; i++) {
    Graph G = rgg.graph2(900 + i, 0.7);
    test_topsort(G);
  }
  std::cout << "Long cycle..." << std::endl;
  test_topsort(rgg.cycle(50'000));
}


/*######################################################################################*/

int main() {
 try {
   run_tests();
   std::cout << "All tests passed." << std::endl;
 } catch (const TestFailed&) {}

  const Graph SMALL_DAGS[] = {
  {{ {1}, {2}, {3}, {4}, {} }},
  {{ {1}, {2, 4}, {3}, {4}, {}, {} }},
  {{ {1}, {2
  , 5}, {3}, {4}, {}, {} }},
  };

  const Graph SMALL_CYCLIC[] = {
  {{ {1}, {2}, {3}, {4}, {0} }},
  {{ {1}, {2, 5}, {3}, {4}, {0}, {4} }},  
  };


  const Graph SMALL_RAND_LAST = {{ {3,4,5,6,7,8,9,13,14,15,}, {3,4,5,8,10,11,13,14,15,}, {3,4,5,6,8,11,12,13,14,15,}, {8,9,10,11,12,15,}, {5,7,8,9,11,12,13,14,15,}, {6,7,8,9,10,12,13,14,15,}, {8,9,12,14,15,}, {8,9,10,11,12,13,14,15,}, {9,10,11,12,15,}, {11,12,13,14,15,}, {11,12,13,15,}, {12,13,}, {13,15,}, {}, {3,15,}, {}, }};

  // const Graph g = SMALL_DAGS[1];
  // const Graph g = SMALL_CYCLIC[1];
  const Graph g = SMALL_RAND_LAST;


  // std::cout << g << std::endl;


  // g.print(std::cout);

  // auto [ is_dag, data ] = topsort(g);
  // topsort(g);


  // std::vector<bool> visit(g.vertices(), false);   
  // std::vector<bool> path_visit(g.vertices(), false);

  // Graph::Iterator it = g.begin();
  // bool dfsVert = dfsVertex(*it, g, visit, path_visit);
  // std::cout << "dfsVertex: " << dfsVert << std::endl;


  // std::vector<Vertex> cycle = get_cycle(g); 
  
  // for (size_t i = 0; i < cycle.size(); i++)
  //   std::cout << cycle[i] << ' ';
  // std::cout << std::endl;

}

#endif


