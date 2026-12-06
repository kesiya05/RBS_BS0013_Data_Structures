#include "trie.hpp"
#include <cassert>
#include <stdexcept>
#include <vector>
#include <string>

// my tests

// deleting a key that is a prefix of another one, and the other way round
void test_prefix_key_deletion() {
  Trie t;
  assert(t.insert("car") && t.insert("cart") && t.insert("carts"));
  assert(t.erase("cart"));                 // in the middle, both neighbours stay
  assert(t.contains("car") && t.contains("carts") && !t.contains("cart"));
  assert(t.starts_with("cart"));           // still the path to "carts"
  assert(t.erase("carts"));                // now the "t" and "s" nodes are pruned
  assert(!t.starts_with("cart") && t.starts_with("car") && t.contains("car"));
  assert((t.complete("c")==std::vector<std::string>{"car"}));
  assert(t.size()==1);
}

// bad input must throw and must not change the trie
void test_invalid_does_not_modify() {
  Trie t;
  assert(t.insert("dog"));
  bool threw=false;
  try { t.insert("do9"); } catch(const std::invalid_argument&) { threw=true; }
  assert(threw);
  threw=false;
  try { t.insert(""); } catch(const std::invalid_argument&) { threw=true; }
  assert(threw);
  threw=false;
  try { (void)t.contains("doG"); } catch(const std::invalid_argument&) { threw=true; }
  assert(threw);
  threw=false;
  try { (void)t.complete("D"); } catch(const std::invalid_argument&) { threw=true; }
  assert(threw);
  // "do9" would have created nothing, so "do" has only one completion
  assert(t.size()==1 && (t.complete("do")==std::vector<std::string>{"dog"}));
  assert(!t.erase("") && !t.erase("do") && !t.erase("dogs") && t.size()==1);
}

// completion order, a prefix that is itself a key, and missing prefixes
void test_completion_order() {
  Trie t;
  for(const char* w : {"zebra","a","ab","abc","b","ba","abd"}) assert(t.insert(w));
  assert((t.complete("")==std::vector<std::string>{"a","ab","abc","abd","b","ba","zebra"}));
  assert((t.complete("ab")==std::vector<std::string>{"ab","abc","abd"}));
  assert(t.complete("c").empty() && t.complete("abx").empty());
  assert(t.starts_with("") && t.starts_with("zeb") && !t.starts_with("zz"));
}

int main() {
  Trie t;
  assert(t.size()==0 && t.starts_with(""));
  assert(!t.contains("") && !t.contains("cat"));
  assert(t.insert("car") && t.insert("cart") && t.insert("cat"));
  assert(!t.insert("car") && t.size()==3);
  assert(t.contains("car") && !t.contains("ca") && t.starts_with("ca"));
  assert((t.complete("ca")==std::vector<std::string>{"car","cart","cat"}));
  assert(t.erase("car") && !t.contains("car") && t.contains("cart"));
  assert(!t.erase("car") && t.size()==2);
  assert(t.erase("cart") && t.erase("cat"));
  assert(t.complete("").empty() && t.size()==0);
  bool invalid=false;
  try { t.insert("Cat"); } catch(const std::invalid_argument&) { invalid=true; }
  assert(invalid);

  test_prefix_key_deletion();
  test_invalid_does_not_modify();
  test_completion_order();
}
