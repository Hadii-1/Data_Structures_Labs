#pragma once
#include<iostream>
#include<string>
using namespace std;

struct Patient {
    int PatientID;
    string PatientName;
    string Disease;
    float SeverityScore;
};

struct node {
    Patient data;
    node* left;
    node* right;
    node(Patient p) {
        data = p;
        left = right = nullptr;
    }
};

class PatientBST {
    node* root;

    node* insert(node* root, Patient p, bool& inserted) {
        if (root == nullptr) {
            inserted = true;
            return new node(p);
        }
        if (p.PatientID < root->data.PatientID)
            root->left = insert(root->left, p, inserted);
        else if (p.PatientID > root->data.PatientID)
            root->right = insert(root->right, p, inserted);
        else
            inserted = false;
        return root;
    }

    node* search(node* root, int id) {
        if (root == nullptr)
            return nullptr;
        if (root->data.PatientID == id)
            return root;
        if (id < root->data.PatientID)
            return search(root->left, id);
        return search(root->right, id);
    }

    node* findMin(node* root) {
        while (root && root->left != nullptr)
            root = root->left;
        return root;
    }

    node* deleteNode(node* root, int id, bool& deleted) {
        if (root == nullptr)
            return root;

        if (id < root->data.PatientID)
            root->left = deleteNode(root->left, id, deleted);
        else if (id > root->data.PatientID)
            root->right = deleteNode(root->right, id, deleted);
        else {
            deleted = true;
            if (root->left == nullptr) {
                node* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == nullptr) {
                node* temp = root->left;
                delete root;
                return temp;
            }
            node* temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data.PatientID, deleted);
        }
        return root;
    }

    void inorder(node* root) {
        if (root == nullptr) return;
        inorder(root->left);
        cout << root->data.PatientID << " ";
        inorder(root->right);
    }

    void preorder(node* root) {
        if (root == nullptr) return;
        cout << root->data.PatientID << " ";
        preorder(root->left);
        preorder(root->right);
    }

    void postorder(node* root) {
        if (root == nullptr) return;
        postorder(root->left);
        postorder(root->right);
        cout << root->data.PatientID << " ";
    }

    int height(node* root) {
        if (root == nullptr)
            return -1;

        int l = height(root->left);
        int r = height(root->right);

        return max(l, r) + 1;
    }

    int countCritical(node* root, float threshold) {
        if (root == nullptr) return 0;
        int count = 0;
        if (root->data.SeverityScore >= threshold) count = 1;
        return count + countCritical(root->left, threshold) + countCritical(root->right, threshold);
    }

    node* findMax(node* root) {
        while (root && root->right != nullptr)
            root = root->right;
        return root;
    }

public:
    PatientBST() {
        root = nullptr;
    }

    bool insertPatient(int id, string name, string disease, float severity) {
        Patient p{ id, name, disease, severity };
        bool inserted = false;
        root = insert(root, p, inserted);
        return inserted;
    }

    Patient* searchPatient(int id) {
        node* res = search(root, id);
        if (res == nullptr) return nullptr;
        return &res->data;
    }

    bool deletePatient(int id) {
        bool deleted = false;
        root = deleteNode(root, id, deleted);
        return deleted;
    }

    bool updateSeverity(int id, float newSeverity) {
        node* res = search(root, id);
        if (res == nullptr) return false;
        res->data.SeverityScore = newSeverity;
        return true;
    }

    int countCriticalPatients(float threshold) {
        return countCritical(root, threshold);
    }

    void displayInorder() {
        inorder(root);
    }

    void displayPreorder() {
        preorder(root);
    }

    void displayPostorder() {
        postorder(root);
    }

    Patient findMin() {
        node* res = findMin(root);
        if (res) return res->data;
        return Patient();
    }

    Patient findMax() {
        node* res = findMax(root);
        if (res) return res->data;
        return Patient();
    }

    int getHeight() {
        if (root == nullptr)
            return 0;
        return height(root);
    }
};