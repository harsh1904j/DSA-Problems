/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == NULL) return NULL;
        if (root->val == key) return helper(root);
        TreeNode* current = root;
        while (current != NULL) {
            if (key < current->val) {
                if (current->left != NULL && current->left->val == key) {
                    current->left = helper(current->left);
                    break;
                }
                current = current->left;
            } else {
                if (current->right != NULL && current->right->val == key) {
                    current->right = helper(current->right);
                    break;
                }
                current = current->right;
            }
        }
        return root;
    }

private:
    TreeNode* helper(TreeNode* root) {
        TreeNode* replacement = NULL;
        if (root->left == NULL) {
            replacement = root->right;
        } else if (root->right == NULL) {
            replacement = root->left;
        } else {
            TreeNode* lastRight = findLastRight(root->left);
            lastRight->right = root->right;
            replacement = root->left;
        }
        delete root;
        return replacement;
    }

    TreeNode* findLastRight(TreeNode* root) {
        while (root->right != NULL) {
            root = root->right;
        }
        return root;
    }
};