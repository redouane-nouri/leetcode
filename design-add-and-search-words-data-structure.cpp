/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
struct TrieNode {
  char c;
  TrieNode *child;
  TrieNode *next;
  bool isEnd;

  TrieNode(char c = '\0') : c(c), isEnd(false), child(nullptr), next(nullptr) {}
};

class Trie {
  TrieNode *root;

  bool dfs(TrieNode *node, const string &s, int i) {
    if (i == s.size())
      return node->isEnd;

    node = node->child;

    if (s[i] == '.') {
      while (node) {
        if (dfs(node, s, i + 1))
          return true;

        node = node->next;
      }

      return false;
    }

    while (node && node->c != s[i])
      node = node->next;

    if (!node)
      return false;

    return dfs(node, s, i + 1);
  }

public:
  Trie() : root(new TrieNode()) {}

  void insert(const string &s) {
    TrieNode *node = root;

    for (const char &c : s) {
      TrieNode *curr = node->child;

      while (curr && curr->c != c)
        curr = curr->next;

      if (!curr) {
        curr = new TrieNode(c);
        curr->next = node->child;
        node->child = curr;
      }

      node = curr;
    }

    node->isEnd = true;
  }

  bool query(string &s) { return dfs(root, s, 0); }
};

class WordDictionary {
  Trie trie;

public:
  WordDictionary() {}

  void addWord(string word) { trie.insert(word); }

  bool search(string word) { return trie.query(word); }
};
