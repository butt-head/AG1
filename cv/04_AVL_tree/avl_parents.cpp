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
#include <random>
#include <type_traits>

// We use std::set as a reference to check our implementation.
// It is not available in progtest :)
#include <set>

template < typename T >
struct Ref {
  size_t size() const { return _data.size(); }
  const T* find(const T& value) const {
    auto it = _data.find(value);
    if (it == _data.end()) return nullptr;
    return &*it;
  }
  bool insert(const T& value) { return _data.insert(value).second; }
  bool erase(const T& value) { return _data.erase(value); }

  auto begin() const { return _data.begin(); }
  auto end() const { return _data.end(); }

  private:
  std::set<T> _data;
};

#endif


namespace config {
  // Enable to check that the tree is AVL balanced.
  inline constexpr bool CHECK_DEPTH = false;

  // Disable if your implementation does not have parent pointers
  inline constexpr bool PARENT_POINTERS = true; // true
}


/*######################################################################################*/
// TODO implement
template < typename T >
struct Tree {
  public:
    struct Node 
    {
      T value;
      Node* left;
      Node* right;
      Node* parent;
      int height;
      Node(const T& val) : value(val), left(nullptr), right(nullptr), 
                           parent(nullptr), height(1) 
                          {}
    };

    Node* root;

    Tree() : root(nullptr), m_Size(0) {}
    ~Tree() { deleteTree(root); root = nullptr; }

    // helper functions
    int   height        (Node* node) const;
    void  updateHeight  (Node* node);
    Node* rotateLeft    (Node* x);
    Node* rotateRight   (Node* y);
    Node* findMin(Node* root) const;
    int getBalanceFactor(Node* node) const;
    void printTree() const;
    void printTreeStructure() const {std::cout << "--------------------------------"  << std::endl;
                                     printInOrderStructure(root, 0); std::cout << std::endl;}
    void deleteTree() { deleteTree(root); root = nullptr;}  // delete(root); root = nullptr;


    size_t   size  () const {return m_Size;}
    bool     insert(T value);
    const T* find  (const T& value) const;
    bool     erase (const T& value);

  private:
    Node* insert(Node* root, const T& value);
    Node* find(Node* node, const T& value) const
    {
      if (node == nullptr || 
          node->value == value) return node;
      if (value < node->value)  return find(node->left, value);
      else                      return find(node->right, value);
    }
    Node* erase(Node* root, const T& value);
    void printInOrder(Node* node) const;
    void printInOrderStructure(Node* node, int depth) const;
    void deleteTree(Node* node);


    size_t m_Size;

  public:
    // Needed to test the structure of the tree.
    // Replace Node with the real type of your nodes
    // and implementations with the ones matching
    // your attributes.
    struct TesterInterface {
      // using Node = int;
      static const Node *root(const Tree *t) { return t->root; }
      // Parent of root must be nullptr, ignore if config::PARENT_POINTERS == false
      static const Node *parent(const Node *n) { return n->parent; }
      static const Node *right(const Node *n) { return n->right; }
      static const Node *left(const Node *n) { return n->left; }
      static const T&   value(const Node *n) { return n->value; }
    };

};

/*--------------------------------------------------------------------------------------*/
template <typename T>
int Tree<T>::height(Node *node) const
{
  return (node == nullptr) ? 0 : node->height;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
void Tree<T>::updateHeight(Node *node)
{
  if (node != nullptr) 
  {
    node->height = 1 + std::max(height(node->left), height(node->right));
  }
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
typename Tree<T>::Node* Tree<T>::rotateLeft(Node  *x)
{
  Node* y   = x->right;
  Node* tmp = y->left;

  y->left  = x;
  x->right = tmp;  

  // update parents
    if (tmp != nullptr) 
      tmp->parent = x;
    y->parent = x->parent;
    x->parent = y;

  // update heights  
  updateHeight(x);
  updateHeight(y);

  return y;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
typename Tree<T>::Node* Tree<T>::rotateRight(Node  *y)
{
  Node* x   = y->left;
  Node* tmp = x->right;

  x->right  = y;
  y->left = tmp;  

  // update parents
  if (tmp != nullptr)
    tmp->parent = y;
  x->parent = y->parent;
  y->parent = x;

  // update heights
  updateHeight(y);  
  updateHeight(x);

  return x;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
int Tree<T>::getBalanceFactor(Node *node) const
{
  return (node == nullptr) ? 0 : height(node->left) - height(node->right);
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
typename Tree<T>::Node* Tree<T>::insert(Node *root, const T &value)
{
  if (root == nullptr)
  {
    return new Node(value);
  }

  Node* newNode;

  if (value < root->value) 
  {
    root->left  = insert(root->left,  value);
    newNode = root->left;  
  } 
  else if (value > root->value) 
  {
    root->right = insert(root->right, value);
    newNode = root->right;
  } 
  else 
  {
    // not inserting same value twice
    return root;
  }

  newNode->parent = root; 
  updateHeight(root);
  int balance = getBalanceFactor(root);

  // Left Heavy
  if (balance > 1) 
  {
    if (value < root->left->value) 
    {
      return rotateRight(root);
    } 
    else 
    {
      root->left = rotateLeft(root->left);  // double rot LR 
      return rotateRight(root);
    }
  }
  
  // Right Heavy
  if (balance < -1) 
  {
    if (value > root->right->value)
    {
      return rotateLeft(root);
    } 
    else 
    {
      root->right = rotateRight(root->right);  // double rot RL
      return rotateLeft(root);
    }
  }

  return root;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
typename Tree<T>::Node* Tree<T>::erase(Node* root, const T& value) {
    if (root == nullptr) 
      return nullptr;    // not found 
  
    if (value < root->value) 
      root->left = erase(root->left, value);      // val in left
    else if (value > root->value) 
      root->right = erase(root->right, value);    // val in right
    else 
    {
        // node with value to del found
        if (root->left == nullptr || root->right == nullptr) 
        {
          // one or no child
          Node* temp = (root->left != nullptr) ? root->left : root->right;
          // no child

          if (temp != nullptr)
            temp->parent = root->parent;  // update parent of the replaced node

          if (temp == nullptr) {
              temp = root;
              root = nullptr;
          } else {
              // One child case
              *root = *temp; // Copy the non-empty child
          }
          if (temp != nullptr)
            temp->parent = root; 

          delete temp;       // del original node
        } 
        else 
        {
          // Node with two children
          Node* successor = findMin(root->right);                 // find successor (smallest in the right subtree)
          root->value     = successor->value;                     // copy val of successor
          root->right     = erase(root->right, successor->value); // del successor

          if (root->right != nullptr)
            root->right->parent = root;  // update parent pointer of right
        }
    }

    if (root != nullptr) {
        // Update height and balance factor
        updateHeight(root);
        int balance = getBalanceFactor(root);

        // Left Heavy
        if (balance > 1) {
            if (getBalanceFactor(root->left) >= 0) {
                return rotateRight(root);
            } else {
                root->left = rotateLeft(root->left);
                return rotateRight(root);
            }
        }

        // Right Heavy
        if (balance < -1) {
            if (getBalanceFactor(root->right) <= 0) {
                return rotateLeft(root);
            } else {
                root->right = rotateRight(root->right);
                return rotateLeft(root);
            }
        }
    }

    return root;
}

/*--------------------------------------------------------------------------------------*/
template <typename T>
typename Tree<T>::Node* Tree<T>::findMin(Node* root) const {
    // min = leftmost
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
void Tree<T>::deleteTree(Node* node) 
{
  if (node != nullptr) {
      deleteTree(node->left);
      deleteTree(node->right);
      delete node;
  }
}
/*--------------------------------------------------------------------------------------*/
template<typename T> bool Tree<T>::insert(T value)
{
  if (find(value) != nullptr) 
    return false; 
  
  root = insert(root, value);
  m_Size++;
  return true;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
const T* Tree<T>::find(const T& value) const {
    const Node* result = find(root, value);
    return (result != nullptr) ? &result->value : nullptr;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
bool Tree<T>::erase(const T &value)
{
  // find node 
  Node* nodeToRemove = find(root, value);
  if (nodeToRemove == nullptr) 
    return false;

  // removal
  root = erase(root, value);
  
  // update size
  m_Size--;
  return true;
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
void Tree<T>::printInOrder(Node *node) const
{
  if (node != nullptr) 
  {
    printInOrder(node->left);
    std::cout << node->value << " ";
    printInOrder(node->right);
  }
}
/*--------------------------------------------------------------------------------------*/
template <typename T>
void Tree<T>::printTree() const
{
  printInOrder(root);
  std::cout << std::endl;
}

/*--------------------------------------------------------------------------------------*/
template <typename T>
void Tree<T>::printInOrderStructure(Node* node, int depth) const 
{
    if (node != nullptr) 
    {
        printInOrderStructure(node->right, depth + 1);
        for (int i = 0; i < depth; ++i) 
            std::cout << "    "; // indentation
        
        std::cout << node->value << std::endl;
        printInOrderStructure(node->left, depth + 1);
        
    }
}

/*######################################################################################*/
#ifndef __PROGTEST__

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

template < typename T >
struct Tester {
  Tester() = default;

  void size() const {
    size_t r = ref.size();
    size_t t = tested.size();
    if (r != t) throw TestFailed(fmt("Size: got %zu but expected %zu.", t, r));
  }

  void find(const T& x) const {
    auto r = ref.find(x);
    auto t = tested.find(x);
    bool found_r = r != nullptr;
    bool found_t = t != nullptr;

    if (found_r != found_t) _throw("Find mismatch", found_r);
    if (found_r && *t != x) throw TestFailed("Find: found different value");
  }

  void insert(const T& x, bool check_tree_ = false) {
    auto succ_r = ref.insert(x);
    auto succ_t = tested.insert(x);
    if (succ_r != succ_t) _throw("Insert mismatch", succ_r);
    size();
    if (check_tree_) check_tree();
  }

  void erase(const T& x, bool check_tree_ = false) {
    bool succ_r = ref.erase(x);
    auto succ_t = tested.erase(x);
    if (succ_r != succ_t) _throw("Erase mismatch", succ_r);
    size();
    if (check_tree_) check_tree();
  }

  struct NodeCheckResult {
    const T* min = nullptr;
    const T* max = nullptr;
    int depth = -1;
    size_t size = 0;
  };

  void check_tree() const {
    using TI = typename Tree<T>::TesterInterface;
    auto ref_it = ref.begin();
    bool check_value_failed = false;
    auto check_value = [&](const T& v) {
      if (check_value_failed) return;
      check_value_failed = (ref_it == ref.end() || *ref_it != v);
      if (!check_value_failed) ++ref_it;
    };

    auto r = check_node(TI::root(&tested), decltype(TI::root(&tested))(nullptr), check_value);
    size_t t_size = tested.size();

    if (t_size != r.size) throw TestFailed(
      fmt("Check tree: size() reports %zu but expected %zu.", t_size, r.size));

    if (check_value_failed) throw TestFailed(
      "Check tree: element mismatch");

    size();
  }

  template < typename Node, typename F >
  NodeCheckResult check_node(const Node* n, const Node* p, F& check_value) const {
    if (!n) return {};
    
    using TI = typename Tree<T>::TesterInterface;
    if constexpr(config::PARENT_POINTERS) {
      if (TI::parent(n) != p) throw TestFailed("Parent mismatch.");
    }

    auto l = check_node(TI::left(n), n, check_value);
    check_value(TI::value(n));
    auto r = check_node(TI::right(n), n, check_value);

    if (l.max && !(*l.max < TI::value(n)))
      throw TestFailed("Max of left subtree is too big.");
    if (r.min && !(TI::value(n) < *r.min))
      throw TestFailed("Min of right subtree is too small.");

    if (config::CHECK_DEPTH && abs(l.depth - r.depth) > 1) throw TestFailed(fmt(
      "Tree is not avl balanced: left depth %i and right depth %i.",
      l.depth, r.depth
    ));

    return {
      l.min ? l.min : &TI::value(n),
      r.max ? r.max : &TI::value(n),
      std::max(l.depth, r.depth) + 1, 1 + l.size + r.size
    };
  }

  static void _throw(const char *msg, bool s) {
    throw TestFailed(fmt("%s: ref %s.", msg, s ? "succeeded" : "failed"));
  }

  Tree<T> tested;
  Ref<T> ref;
};


void test_insert() {
  Tester<int> t;

  for (int i = 0; i < 10; i++) t.insert(i, true);
  for (int i = -10; i < 20; i++) t.find(i);

  for (int i = 0; i < 10; i++) t.insert((1 + i * 7) % 17, true);
  for (int i = -10; i < 20; i++) t.find(i);
}

void test_erase() {
  Tester<int> t;

  for (int i = 0; i < 10; i++) t.insert((1 + i * 7) % 17, true);
  for (int i = -10; i < 20; i++) t.find(i);

  for (int i = 3; i < 22; i += 2) t.erase(i, true);
  for (int i = -10; i < 20; i++) t.find(i);
  
  for (int i = 0; i < 10; i++) t.insert((1 + i * 13) % 17 - 8, true);
  for (int i = -10; i < 20; i++) t.find(i);
  
  for (int i = -4; i < 10; i++) t.erase(i, true);
  for (int i = -10; i < 20; i++) t.find(i);
}

enum RandomTestFlags : unsigned {
  SEQ = 1, NO_ERASE = 2, CHECK_TREE = 4
};

void test_random(size_t size, unsigned flags = 0) {
  Tester<size_t> t;
  std::mt19937 my_rand(24707 + size);

  bool seq = flags & SEQ;
  bool erase = !(flags & NO_ERASE);
  bool check_tree = flags & CHECK_TREE;

  for (size_t i = 0; i < size; i++)
    t.insert(seq ? 2*i : my_rand() % (3*size), check_tree);

  t.check_tree();

  for (size_t i = 0; i < 3*size + 1; i++) t.find(i);

  for (size_t i = 0; i < 30*size; i++) switch (my_rand() % 5) {
    case 1: t.insert(my_rand() % (3*size), check_tree);
      break;
    case 2: if (erase) t.erase(my_rand() % (3*size), check_tree);
      break;
    default:
      t.find(my_rand() % (3*size));
  }

  t.check_tree();
}

/*######################################################################################*/

int main() 
{
  // try {
  //   std::cout << "Insert test..." << std::endl;
  //   test_insert();

  //   std::cout << "Erase test..." << std::endl;
  //   test_erase();
    
  //   std::cout << "Tiny random test..." << std::endl;
  //   test_random(20, CHECK_TREE);
    
  //   std::cout << "Small random test..." << std::endl;
  //   test_random(200, CHECK_TREE);
    
  //   std::cout << "Big random test..." << std::endl;
  //   test_random(50'000);
    
  //   std::cout << "Big sequential test..." << std::endl;
  //   test_random(50'000, SEQ);

  //   std::cout << "All tests passed." << std::endl;
  // } catch (const TestFailed& e) {
  //   std::cout << "Test failed: " << e.what() << std::endl;
  // }

  Tree<int> t1;

  t1.insert(48);
  t1.printTreeStructure();
  t1.insert(5);
  t1.printTreeStructure();
  t1.insert(81);
  t1.printTreeStructure();
  t1.insert(15);
  t1.printTreeStructure();
  t1.insert(72);
  t1.printTreeStructure();
  t1.insert(99);
  t1.printTreeStructure();
  t1.insert(50);
  t1.printTreeStructure();  // looks good
  t1.insert(75);
  t1.printTreeStructure();  // looks good
  t1.insert(85);
  t1.printTreeStructure();  // looks good

  t1.insert(63);
  t1.printTreeStructure();  // looks good
  t1.insert(91);
  t1.printTreeStructure();  // looks good
  t1.insert(65);
  t1.printTreeStructure();  // looks good
  t1.insert(79);
  t1.printTreeStructure();  // looks good

  // t1.erase(81);
  // t1.printTreeStructure();  // looks good
  // t1.erase(73);
  // t1.printTreeStructure();  // looks good

  // t1.insert(48);
  // t1.printTreeStructure();
  // t1.insert(15);
  // t1.printTreeStructure();
  // t1.insert(81);
  // t1.printTreeStructure();
  // t1.insert(7);
  // t1.printTreeStructure();
  // t1.insert(61);
  // t1.printTreeStructure();
  // t1.insert(89);
  // t1.printTreeStructure();
  // t1.insert(73);
  // t1.printTreeStructure();  // looks good
  // t1.insert(84);
  // t1.printTreeStructure();  // looks good
  // t1.insert(99);
  // t1.printTreeStructure();  // looks good

  // t1.insert(87);
  // t1.printTreeStructure();  // looks good
  // t1.insert(66);
  // t1.printTreeStructure();  // looks good
  // t1.insert(21);
  // t1.printTreeStructure();  // looks good
  // t1.insert(33);
  // t1.printTreeStructure();  // looks good

  // t1.erase(81);
  // t1.printTreeStructure();  // looks good
  // t1.erase(73);
  // t1.printTreeStructure();  // looks good

  // // // AVl strom z prednasky
  // // t1.insert(62);
  // // t1.printTreeStructure();
  // // t1.insert(41);
  // // t1.printTreeStructure();
  // // t1.insert(27);
  // // t1.printTreeStructure();
  // // t1.insert(49);
  // // t1.printTreeStructure();
  // // t1.insert(10);
  // // t1.printTreeStructure();
  // // t1.insert(53);
  // // t1.printTreeStructure();
  // // t1.insert(56);
  // // t1.printTreeStructure();  // looks good


  // t1.printTreeStructure();
  // std::cout << "size: " << t1.size() << std::endl; 

  // // std::cout << "find: " << t1.find(5) << std::endl;
  // // std::cout << "find: " << t1.find(41) << std::endl;
  // // std::cout << "find: " << t1.find(10) << std::endl;
  // // std::cout << "find: " << t1.find(53) << std::endl;
  // // std::cout << "find: " << t1.find(62) << std::endl;
  // // std::cout << "find: " << t1.find(0) << std::endl;

  // t1.deleteTree();

}

#endif

