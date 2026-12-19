/* Structure of binary tree Node
class Node {
  public:
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};*/

class Solution {
  public:
  Node* mapParents(Node* root, int target, unordered_map<Node*, Node*>& parent) {
      Node* start = nullptr;
      queue<Node*> q;
      q.push(root);
      parent[root] = nullptr;

      while (!q.empty()) {
          Node* cur = q.front();
          q.pop();
          if (cur->data == target) start = cur;
          if (cur->left) {
              parent[cur->left] = cur;
              q.push(cur->left);
          }
          if (cur->right) {
              parent[cur->right] = cur;
              q.push(cur->right);
          }
      }
      return start;
  }

  int findTime(Node* start, unordered_map<Node*, Node*>& parent) {
      unordered_set<Node*> visited;
      queue<Node*> q;
      q.push(start);
      visited.insert(start);
      int time = 0;

      while (!q.empty()) {
          int sz = q.size();
          bool burned = false;
          while (sz--) {
              Node* cur = q.front();
              q.pop();
              Node* neighbors[3] = {cur->left, cur->right, parent[cur]};
              for (Node* nxt : neighbors) {
                  if (nxt && !visited.count(nxt)) {
                      visited.insert(nxt);
                      q.push(nxt);
                      burned = true;
                  }
              }
          }
          if (burned) time++;
      }
      return time;
  }
    int minTime(Node* root, int target) {
        unordered_map<Node*, Node*> parent;
        Node* start = mapParents(root, target, parent);
        return findTime(start, parent);
        
    }
};