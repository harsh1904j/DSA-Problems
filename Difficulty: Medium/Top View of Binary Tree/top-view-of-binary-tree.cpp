/* 
class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
}; */

class Solution {
  public:
    vector<int> topView(Node* root) {
        vector<int> ans;
        if (!root) return ans;

        map<int, int> mpp;             
        queue<pair<Node*, int>> q;
        q.push({root, 0});
    
        while (!q.empty()) {
            auto [node, hd] = q.front();
            q.pop();
            if (!mpp.count(hd)) mpp[hd] = node->data;
            if (node->left)  q.push({node->left, hd - 1});
            if (node->right) q.push({node->right, hd + 1});
        }
    
        for (auto& [hd, val] : mpp) ans.push_back(val);
        return ans;
    }
};