/* Structure of a Binary Tree node
class Node {
  public:
    int data;
    Node* left, *right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
    bool isLeaf(Node* node) {
        return !node->left && !node->right;
    }

    void addLeft(Node* root, vector<int>& res) {
        Node* cur = root->left;
        while (cur) {
            if (!isLeaf(cur)) res.push_back(cur->data);
            cur = cur->left ? cur->left : cur->right;
        }
    }

    void addLeaves(Node* node, vector<int>& res) {
        if (isLeaf(node)) {
            res.push_back(node->data);
            return;
        }
        if (node->left) addLeaves(node->left, res);
        if (node->right) addLeaves(node->right, res);
    }

    void addRight(Node* root, vector<int>& res) {
        Node* cur = root->right;
        vector<int> temp;
        while (cur) {
            if (!isLeaf(cur)) temp.push_back(cur->data);
            cur = cur->right ? cur->right : cur->left;
        }
        for (int i = (int)temp.size() - 1; i >= 0; i--) {
            res.push_back(temp[i]);
        }
    }

public:
    vector<int> boundaryTraversal(Node* root) {
        vector<int> res;
        if (!root) return res;
        if (!isLeaf(root)) res.push_back(root->data);
        addLeft(root, res);
        addLeaves(root, res);
        addRight(root, res);
        return res;
    }
};