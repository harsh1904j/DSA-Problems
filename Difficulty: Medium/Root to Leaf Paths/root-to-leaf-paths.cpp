/* Definition for Node
class Node {
  public:
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
  void solve(Node* root, vector<int>& path, vector<vector<int>>& result) {
      if (root == nullptr) return;
      path.push_back(root->data);           
      if (root->left == nullptr && root->right == nullptr) {
          result.push_back(path);             
      } else {
          solve(root->left, path, result);
          solve(root->right, path, result);
      }
      path.pop_back();                         
  }
    vector<vector<int>> paths(Node* root) {
        vector<vector<int>> result;
        vector<int> path;
        solve(root, path, result);
        return result;
        
    }
};