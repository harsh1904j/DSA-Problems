/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        unordered_map<TreeNode*, TreeNode*> parent;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* node = q.front();
            q.pop();
            if (node->left) {
                parent[node->left] = node;
                q.push(node->left);
            }
            if (node->right) {
                parent[node->right] = node;
                q.push(node->right);
            }
        }
        unordered_set<TreeNode*> seen;
        q.push(target);
        seen.insert(target);
        int dist = 0;
        while (!q.empty() && dist < k) {
            int size = q.size();
            while (size--) {
                TreeNode* node = q.front();
                q.pop();
                for (TreeNode* next : {node->left, node->right, parent.count(node) ? parent[node] : nullptr}) {
                    if (next && !seen.count(next)) {
                        seen.insert(next);
                        q.push(next);
                    }
                }
            }
            dist++;
        }
        vector<int> res;
        while (!q.empty()) {
            res.push_back(q.front()->val);
            q.pop();
        }
        return res;
    }
};