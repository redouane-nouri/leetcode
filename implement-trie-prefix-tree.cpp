/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Trie {

  struct TrieNode {
    char c;
    TrieNode *child;
    TrieNode *next;
    bool isEnd;
    TrieNode(char c = '\0')
        : c(c), child(nullptr), next(nullptr), isEnd(false) {}
  };

  TrieNode *root;

  bool query(const string &s, const bool &isPrefix = false) {
    TrieNode *node = root;

    for (const char &c : s) {
      node = node->child;

      while (node && node->c != c)
        node = node->next;

      if (!node)
        return false;
    }

    return node->isEnd || isPrefix;
  }

public:
  Trie() { root = new TrieNode(); }

  void insert(const string &word) {
    TrieNode *node = root;

    for (const char &c : word) {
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

  bool search(const string &word) { return query(word); }

  bool startsWith(const string &prefix) { return query(prefix, true); }
};
