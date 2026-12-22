template <typename T>
class TreeNode {
public:
    T data;
    TreeNode<T>* left;
    TreeNode<T>* right;
    int height;

    TreeNode(T val) {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 0;          
    }
};

template <typename T>
class AVLTree {
private:
    TreeNode<T>* root;

    int getHeight(TreeNode<T>* node) const {
        if (node == nullptr) return -1;  
        return node->height;
    }

    int getBalanceFactor(TreeNode<T>* node) const {
        if (node == nullptr) return 0;
        return getHeight(node->right) - getHeight(node->left);  
    }

    void updateHeight(TreeNode<T>* node) {
        if (node != nullptr) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }

    TreeNode<T>* rotateRight(TreeNode<T>* y) {
        TreeNode<T>* x = y->left;
        TreeNode<T>* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    TreeNode<T>* rotateLeft(TreeNode<T>* x) {
        TreeNode<T>* y = x->right;
        TreeNode<T>* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    TreeNode<T>* balanceNode(TreeNode<T>* node) {
        if (node == nullptr) return nullptr;

        updateHeight(node);
        int bf = getBalanceFactor(node);
        // left heavy
        if (bf < -1) {
            if (getBalanceFactor(node->left) > 0) {   
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);                
        }
          // right heavy
        if (bf > 1) {
            if (getBalanceFactor(node->right) < 0) {  
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);                  
        }

        return node;
    }

    TreeNode<T>* insertHelper(TreeNode<T>* node, const T& val) {
        if (node == nullptr) {
            return new TreeNode<T>(val);
        }

        if (val < node->data) {
            node->left = insertHelper(node->left, val);
        } else if (node->data < val) {
            node->right = insertHelper(node->right, val);
        } else {
        
            node->data = val;
            return node;
        }

        return balanceNode(node);
    }

    TreeNode<T>* findMin(TreeNode<T>* node) const {
        TreeNode<T>* current = node;
        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    TreeNode<T>* removeHelper(TreeNode<T>* node, const T& val) {
        if (node == nullptr) return nullptr;

        if (val < node->data) {
            node->left = removeHelper(node->left, val);
        } else if (node->data < val) {
            node->right = removeHelper(node->right, val);
        } else {
           
            if (node->left == nullptr || node->right == nullptr) {
                TreeNode<T>* temp = node->left ? node->left : node->right;
                if (temp == nullptr) {
                    delete node;
                    return nullptr;
                } else {
                    *node = *temp;
                    delete temp;
                }
            } else {
                TreeNode<T>* successor = findMin(node->right);
                node->data = successor->data;
                node->right = removeHelper(node->right, successor->data);
            }
        }

        return balanceNode(node);
    }

    bool searchHelper(TreeNode<T>* node, const T& target, T& outResult) const {
        if (node == nullptr) return false;

        if (target == node->data) {
            outResult = node->data;
            return true;
        } else if (target < node->data) {
            return searchHelper(node->left, target, outResult);
        } else {
            return searchHelper(node->right, target, outResult);
        }
    }

    void inorderHelper(TreeNode<T>* node) const {
        if (node == nullptr) return;
        inorderHelper(node->left);
        node->data.display();
        inorderHelper(node->right);
    }

    void clearHelper(TreeNode<T>* node) {
        if (node == nullptr) return;
        clearHelper(node->left);
        clearHelper(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        clear();
    }

    void insert(const T& val) {
        root = insertHelper(root, val);
    }

    void remove(const T& val) {
        root = removeHelper(root, val);
    }

    bool search(const T& target, T& outResult) const {
        return searchHelper(root, target, outResult);
    }

    bool contains(const T& target) const {
        T dummy;
        return searchHelper(root, target, dummy);
    }

    void inorder() const {
        if (root == nullptr) {
            cout << "Tree is empty." << endl;
            return;
        }
        inorderHelper(root);
    }

    void clear() {
        clearHelper(root);
        root = nullptr;
    }
};