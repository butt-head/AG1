#ifndef __PROGTEST__
#include <cassert>
#include <iomanip>
#include <cstdint>
#include <iostream>
#include <memory>
#include <limits>
#include <optional>
#include <algorithm>
#include <bitset>
#include <list>
#include <array>
#include <vector>
#include <deque>
#include <unordered_set>
#include <unordered_map>
#include <stack>
#include <queue>
#include <random>
#include <type_traits>

#endif

struct TextEditorBackend
{

public:
  TextEditorBackend(const std::string &text);  // done
  size_t size() const;                         // done
  size_t lines() const;                        // done         

  char at(size_t i) const;                     // done
  void edit(size_t i, char c);                 // done
  void insert(size_t i, char c);               // done
  void erase(size_t i);

  void print() const;   

  size_t line_start(size_t r) const;
  size_t line_length(size_t r) const;
  size_t char_to_line(size_t i) const;

private:
  std::string text;
  std::vector<size_t> line_starts;
};

TextEditorBackend::TextEditorBackend(const std::string &text)
                                    : text(text)
{
  // Inicializace line_starts
  size_t current_line_start = 0;
  for (size_t i = 0; i < text.size(); ++i)
  {
    if (text[i] == '\n')
    {
      line_starts.push_back(current_line_start);
      current_line_start = i + 1;
    }
  }
  line_starts.push_back(current_line_start);
}

size_t TextEditorBackend::size() const {  return text.size(); }

size_t TextEditorBackend::lines() const { return line_starts.size(); }

char TextEditorBackend::at(size_t i) const
{
  if (i >= size())
    throw std::out_of_range("Index out of range");
  return text[i];
}

void TextEditorBackend::edit(size_t i, char c)
{
  if (i >= size())
    throw std::out_of_range("Index out of range");

  char replaced_char = text[i];
  
  text[i] = c;

  if (replaced_char == '\n' || c == '\n')
  {
    line_starts.clear();
    size_t current_line_start = 0;

    for (size_t j = 0; j < text.size(); ++j)
    {
      if (text[j] == '\n')
      {
        line_starts.push_back(current_line_start);
        current_line_start = j + 1;
      }
    }

    line_starts.push_back(current_line_start);
  }
}

void TextEditorBackend::insert(size_t i, char c)
{
  if (i > size())
    throw std::out_of_range("Index out of range");

  text.insert(text.begin() + i, c);

  // Update line_starts
  line_starts.clear();
  size_t current_line_start = 0;

  for (size_t j = 0; j < text.size(); ++j)
  {
    if (text[j] == '\n')
    {
      line_starts.push_back(current_line_start);
      current_line_start = j + 1;
    }
  }

  line_starts.push_back(current_line_start);
}

void TextEditorBackend::erase(size_t i) {
    if (i >= size()) {
        throw std::out_of_range("Index out of range");
    }
    text.erase(text.begin() + i);

    // update line_starts
    line_starts.clear();
    size_t current_line_start = 0;

    for (size_t j = 0; j < text.size(); ++j) {
        if (text[j] == '\n') {
            line_starts.push_back(current_line_start);
            current_line_start = j + 1;
        }
    }

    line_starts.push_back(current_line_start);
}

size_t TextEditorBackend::line_start(size_t r) const
{
  if (r >= lines())
    throw std::out_of_range("Index out of range");
  return line_starts[r];
}

size_t TextEditorBackend::line_length(size_t r) const
{
  if (r >= lines())
    throw std::out_of_range("Index out of range");
  size_t next_line_start = (r + 1 < lines()) ? line_starts[r + 1] : size();
  return next_line_start - line_starts[r];
}

size_t TextEditorBackend::char_to_line(size_t i) const
{
  if (i >= size())
    throw std::out_of_range("Index out of range");

  auto it = std::upper_bound(line_starts.begin(), line_starts.end(), i);

  if (it == line_starts.begin())
    return 0; // i before first line

  return std::distance(line_starts.begin(), it) - 1;
}

void TextEditorBackend::print() const
{
  for (size_t i = 0; i < size(); ++i)
    std::cout << at(i);
  std::cout << std::endl;
}

#ifndef __PROGTEST__

// ////////////////// Dark magic, ignore ////////////////////////

template < typename T >
auto quote(const T& t) { return t; }

std::string quote(const std::string& s) {
  std::string ret = "\"";
  for (char c : s) if (c != '\n') ret += c; else ret += "\\n";
  return ret + "\"";
}

#define STR_(a) #a
#define STR(a) STR_(a)

#define CHECK_(a, b, a_str, b_str) do { \
    auto _a = (a); \
    decltype(a) _b = (b); \
    if (_a != _b) { \
      std::cout << "Line " << __LINE__ << ": Assertion " \
        << a_str << " == " << b_str << " failed!" \
        << " (lhs: " << quote(_a) << ")" << std::endl; \
      fail++; \
    } else ok++; \
  } while (0)

#define CHECK(a, b) CHECK_(a, b, #a, #b)

#define CHECK_ALL(expr, ...) do { \
    std::array _arr = { __VA_ARGS__ }; \
    for (size_t _i = 0; _i < _arr.size(); _i++) \
      CHECK_((expr)(_i), _arr[_i], STR(expr) "(" << _i << ")", _arr[_i]); \
  } while (0)

#define CHECK_EX(expr, ex) do { \
    try { \
      (expr); \
      fail++; \
      std::cout << "Line " << __LINE__ << ": Expected " STR(expr) \
        " to throw " #ex " but no exception was raised." << std::endl; \
    } catch (const ex&) { ok++; \
    } catch (...) { \
      fail++; \
      std::cout << "Line " << __LINE__ << ": Expected " STR(expr) \
        " to throw " #ex " but got different exception." << std::endl; \
    } \
  } while (0)
 
// ////////////////// End of dark magic ////////////////////////


std::string text(const TextEditorBackend& t) {
  std::string ret;
  for (size_t i = 0; i < t.size(); i++) ret.push_back(t.at(i));
  return ret;
}


//   s.print();

void test1(int& ok, int& fail) {
	TextEditorBackend s("123\n456\n789");
  CHECK(s.size(), 11);
	CHECK(text(s), "123\n456\n789");
  CHECK(s.lines(), 3);
  CHECK_ALL(s.char_to_line, 0,0,0,0, 1,1,1,1, 2,2,2);
  CHECK_ALL(s.line_start, 0, 4, 8);
  CHECK_ALL(s.line_length, 4, 4, 3);
}

void test2(int& ok, int& fail) {
	TextEditorBackend t("123\n456\n789\n");
  CHECK(t.size(), 12);
	CHECK(text(t), "123\n456\n789\n");
  CHECK(t.lines(), 4);
  CHECK_ALL(t.char_to_line, 0,0,0,0, 1,1,1,1, 2,2,2,2);
  CHECK_ALL(t.line_start, 0, 4, 8, 12);
  CHECK_ALL(t.line_length, 4, 4, 4, 0);
}

void test3(int& ok, int& fail) {
	TextEditorBackend t("asdfasdfasdf");

  CHECK(t.size(), 12);
  CHECK(text(t), "asdfasdfasdf");
	CHECK(t.lines(), 1);
  CHECK_ALL(t.char_to_line, 0,0,0,0, 0,0,0,0, 0,0,0,0);
	CHECK(t.line_start(0), 0);
	CHECK(t.line_length(0), 12);
	
	t.insert(0, '\n');
  CHECK(t.size(), 13);
  CHECK(text(t), "\nasdfasdfasdf");
  CHECK(t.lines(), 2);                    
  CHECK_ALL(t.line_start, 0, 1);
	
  t.insert(4, '\n');
  CHECK(t.size(), 14);
  CHECK(text(t), "\nasd\nfasdfasdf");
	CHECK(t.lines(), 3);
  CHECK_ALL(t.line_start, 0, 1, 5);
	
  t.insert(t.size(), '\n');
  CHECK(t.size(), 15);
  CHECK(text(t), "\nasd\nfasdfasdf\n");
	CHECK(t.lines(), 4);                    
  CHECK_ALL(t.line_start, 0, 1, 5, 15);
	

  t.print();

	t.edit(t.size() - 1, 'H');
  CHECK(t.size(), 15);
  CHECK(text(t), "\nasd\nfasdfasdfH");

  t.print();

  CHECK(t.lines(), 3);                    // fails here!! - line 291  
  CHECK_ALL(t.line_start, 0, 1, 5);

  t.erase(8);
  CHECK(t.size(), 14);
  CHECK(text(t), "\nasd\nfasfasdfH");
	CHECK(t.lines(), 3);                  
  CHECK_ALL(t.line_start, 0, 1, 5);

  t.erase(4);
  CHECK(t.size(), 13);
  CHECK(text(t), "\nasdfasfasdfH");
	CHECK(t.lines(), 2);                    
  CHECK_ALL(t.line_start, 0, 1);



}





void test_ex(int& ok, int& fail) {
	TextEditorBackend t("123\n456\n789\n");
  CHECK_EX(t.at(12), std::out_of_range);

  CHECK_EX(t.insert(13, 'a'), std::out_of_range);
  CHECK_EX(t.edit(12, 'x'), std::out_of_range);
  CHECK_EX(t.erase(12), std::out_of_range);

  CHECK_EX(t.line_start(4), std::out_of_range);
  CHECK_EX(t.line_start(40), std::out_of_range);
  CHECK_EX(t.line_length(4), std::out_of_range);
  CHECK_EX(t.line_length(6), std::out_of_range);
  CHECK_EX(t.char_to_line(12), std::out_of_range);
  CHECK_EX(t.char_to_line(25), std::out_of_range);
}

int main() {
  int ok = 0, fail = 0;
  if (!fail) test1(ok, fail);
  if (!fail) test2(ok, fail);
  if (!fail) test3(ok, fail);
  if (!fail) test_ex(ok, fail);   // all passed
  
  if (!fail) std::cout << "Passed all " << ok << " tests!" << std::endl;
  else std::cout << "Failed " << fail << " of " << (ok + fail) << " tests." << std::endl;
}

#endif


