#include <iostream>
#include <queue>
#include <omp.h>

using namespace std;

// Node structure
class node {
public:
    int data;
    node *left, *right;
};

// BFS Class
class Breadthfs {

public:

    // Insert node in tree
    node* insert(node *root, int data) {

        // If tree is empty
        if (!root) {

            root = new node;

            root->data = data;

            root->left = NULL;
            root->right = NULL;

            return root;
        }

        // Queue for level order insertion
        queue<node*> q;

        q.push(root);

        while (!q.empty()) {

            node *temp = q.front();

            q.pop();

            // Insert at left side
            if (temp->left == NULL) {

                temp->left = new node;

                temp->left->data = data;

                temp->left->left = NULL;
                temp->left->right = NULL;

                return root;
            }
            else {
                q.push(temp->left);
            }

            // Insert at right side
            if (temp->right == NULL) {

                temp->right = new node;

                temp->right->data = data;

                temp->right->left = NULL;
                temp->right->right = NULL;

                return root;
            }
            else {
                q.push(temp->right);
            }
        }

        return root;
    }

    // Parallel BFS Traversal
    void bfs(node *head) {

        if (head == NULL) {
            cout << "Tree is empty";
            return;
        }

        queue<node*> q;

        q.push(head);

        cout << "\nBFS Traversal: ";

        while (!q.empty()) {

            int qSize = q.size();

            #pragma omp parallel for
            for (int i = 0; i < qSize; i++) {

                node *currNode;

                // Critical section for queue access
                #pragma omp critical
                {
                    currNode = q.front();

                    q.pop();

                    cout << currNode->data << " ";

                    // Push left child
                    if (currNode->left) {
                        q.push(currNode->left);
                    }

                    // Push right child
                    if (currNode->right) {
                        q.push(currNode->right);
                    }
                }
            }
        }

        cout << endl;
    }
};

int main() {

    Breadthfs b;

    node *root = NULL;

    int data;

    char ans;

    cout << "===== Parallel BFS using OpenMP =====\n";

    do {

        cout << "\nEnter node data: ";
        cin >> data;

        root = b.insert(root, data);

        cout << "Do you want to insert another node? (y/n): ";
        cin >> ans;

    } while (ans == 'y' || ans == 'Y');

    b.bfs(root);

    return 0;
}
