#include "trie.hpp"
#include <stdexcept>

std::size_t Trie::index(char c) {
  if(c<'a'||c>'z') throw std::invalid_argument("lowercase a-z required");
  return static_cast<std::size_t>(c-'a');
}

// check every character first, so a bad key throws before anything is created
bool Trie::insert(const std::string& word) {
  if(word.empty()) throw std::invalid_argument("empty key");
  for(char c:word) index(c);

  Node* node = &root_;
  for(char c:word) {
    auto& next = node->child[index(c)];
    if(!next) next = std::make_unique<Node>();  // reuse the shared path if it's there
    node = next.get();
  }
  if(node->terminal) return false;  // already a key
  node->terminal = true;
  ++count_;
  return true;
}

// the path existing isn't enough, the last node has to be marked as a word
bool Trie::contains(const std::string& word) const {
  if(word.empty()) return false;
  for(char c:word) index(c);

  const Node* node = &root_;
  for(char c:word) {
    node = node->child[index(c)].get();
    if(!node) return false;
  }
  return node->terminal;
}

// only the path has to exist here, "" is always a prefix
bool Trie::starts_with(const std::string& prefix) const {
  for(char c:prefix) index(c);

  const Node* node = &root_;
  for(char c:prefix) {
    node = node->child[index(c)].get();
    if(!node) return false;
  }
  return true;
}

// children are visited a..z, so the words come out sorted.
// path holds the letters from the root to this node.
void Trie::collect(const Node& node, std::string& path, std::vector<std::string>& result) {
  if(node.terminal) result.push_back(path);  // a shorter word comes before its extensions
  for(std::size_t i=0;i<node.child.size();++i) {
    if(node.child[i]) {
      path.push_back(static_cast<char>('a'+i));
      collect(*node.child[i], path, result);
      path.pop_back();
    }
  }
}

std::vector<std::string> Trie::complete(const std::string& prefix) const {
  for(char c:prefix) index(c);

  const Node* node = &root_;
  for(char c:prefix) {
    node = node->child[index(c)].get();
    if(!node) return {};
  }
  std::vector<std::string> result;
  std::string path = prefix;
  collect(*node, path, result);
  return result;
}

// goes down to the end of the word, unmarks it, and on the way back up removes
// child nodes that are no longer needed (not a word and no children).
// returns true if THIS node can be removed by its parent.
bool Trie::erase_at(Node& node, const std::string& word, std::size_t depth, bool& removed) {
  if(depth==word.size()) {
    if(!node.terminal) return false;  // the path exists but it's not a key
    node.terminal = false;
    removed = true;
  } else {
    auto& next = node.child[index(word[depth])];
    if(!next) return false;  // key isn't there
    if(erase_at(*next, word, depth+1, removed)) {
      next.reset();  // unique_ptr frees the child
    }
    if(!removed) return false;
  }
  if(node.terminal) return false;  // still the end of another word
  for(const auto& c:node.child) {
    if(c) return false;  // still on the path of a longer word
  }
  return true;
}

bool Trie::erase(const std::string& word) {
  if(word.empty()) return false;
  for(char c:word) index(c);

  bool removed = false;
  erase_at(root_, word, 0, removed);  // root_ itself is never deleted
  if(removed) --count_;
  return removed;
}
