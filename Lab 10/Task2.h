#pragma once
#include<iostream>
#include<string>
using namespace std;

struct BookNode {
    int bookID;
    string bookTitle;
    string lastBorrowedTime;
    int pages;
    BookNode* left;
    BookNode* right;

    BookNode(int id, string title, int p, string time) {
        bookID = id;
        bookTitle = title;
        pages = p;
        lastBorrowedTime = time;
        left = nullptr;
        right = nullptr;
    }
};

class LibraryBST {

    BookNode* root;

    BookNode* insert(BookNode* root, int id, string title, int pages, string time, bool& inserted) {

        if (root == nullptr) {
            inserted = true;
            return new BookNode(id, title, pages, time);
        }

        if (id < root->bookID) {
            root->left = insert(root->left, id, title, pages, time, inserted);
        }

        else if (id > root->bookID) {
            root->right = insert(root->right, id, title, pages, time, inserted);
        }

        else {
            root->lastBorrowedTime = time;
            inserted = false;
        }

        return root;
    }

    BookNode* search(BookNode* root, int id) {

        if (root == nullptr)
            return nullptr;

        if (root->bookID == id)
            return root;

        if (id < root->bookID)
            return search(root->left, id);

        return search(root->right, id);
    }

    BookNode* findMin(BookNode* root) {

        while (root->left != nullptr)
            root = root->left;

        return root;
    }

    BookNode* deleteNode(BookNode* root, int id) {

        if (root == nullptr)
            return root;

        if (id < root->bookID)
            root->left = deleteNode(root->left, id);

        else if (id > root->bookID)
            root->right = deleteNode(root->right, id);

        else {

            if (root->left == nullptr) {
                BookNode* temp = root->right;
                delete root;
                return temp;
            }

            else if (root->right == nullptr) {
                BookNode* temp = root->left;
                delete root;
                return temp;
            }

            BookNode* temp = findMin(root->right);

            root->bookID = temp->bookID;
            root->bookTitle = temp->bookTitle;
            root->pages = temp->pages;
            root->lastBorrowedTime = temp->lastBorrowedTime;

            root->right = deleteNode(root->right, temp->bookID);
        }

        return root;
    }

    void inorder(BookNode* root) {

        if (root == nullptr)
            return;

        inorder(root->left);
        cout << root->bookID << " ";
        inorder(root->right);
    }

    int height(BookNode* root) {

        if (root == nullptr)
            return 0;

        int l = height(root->left);
        int r = height(root->right);

        if (l > r)
            return l + 1;
        else
            return r + 1;
    }

    int countNodes(BookNode* root) {

        if (root == nullptr)
            return 0;

        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    void storeNodes(BookNode* root, BookNode* arr[], int& index) {

        if (root == nullptr)
            return;

        storeNodes(root->left, arr, index);

        arr[index] = root;
        index++;

        storeNodes(root->right, arr, index);
    }

public:

    LibraryBST() {
        root = nullptr;
    }

    bool insert(int id, string title, int pages, string time) {

        bool inserted = false;

        root = insert(root, id, title, pages, time, inserted);

        return inserted;
    }

    BookNode* search(int id) {

        return search(root, id);
    }

    bool deleteBook(int id) {

        if (search(id) == nullptr)
            return false;

        root = deleteNode(root, id);

        return true;
    }

    void getInOrder() {

        inorder(root);
        cout << endl;
    }

    void getBooksSortedByBorrowTime() {

        int n = countNodes(root);

        if (n == 0)
            return;

        BookNode** arr = new BookNode * [n];

        int index = 0;

        storeNodes(root, arr, index);

        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {

                if (arr[j]->lastBorrowedTime > arr[j + 1]->lastBorrowedTime) {

                    BookNode* temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;

                }
            }
        }

        for (int i = 0; i < n; i++)
            cout << arr[i]->bookID << " ";

        cout << endl;

        delete[] arr;
    }

    BookNode* getLeastRecentlyBorrowed() {

        int n = countNodes(root);

        if (n == 0)
            return nullptr;

        BookNode** arr = new BookNode * [n];

        int index = 0;

        storeNodes(root, arr, index);

        BookNode* least = arr[0];

        for (int i = 1; i < n; i++) {

            if (arr[i]->lastBorrowedTime < least->lastBorrowedTime)
                least = arr[i];
        }

        delete[] arr;

        return least;
    }

    int getHeight() {

        return height(root);
    }

    int getTotalBooks() {

        return countNodes(root);
    }

    BookNode* getMaxPagesBook() {

        int n = countNodes(root);

        if (n == 0)
            return nullptr;

        BookNode** arr = new BookNode * [n];

        int index = 0;

        storeNodes(root, arr, index);

        BookNode* maxBook = arr[0];

        for (int i = 1; i < n; i++) {

            if (arr[i]->pages > maxBook->pages)
                maxBook = arr[i];
        }

        delete[] arr;

        return maxBook;
    }
};