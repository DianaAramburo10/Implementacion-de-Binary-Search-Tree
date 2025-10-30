#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>

class Node { // Clase Node 
public:   // Cada nodo guarda una clave (int) y dos punteros a hijos.
    int key;       // Clave que se usa para ordenar en el BST
    Node* left;    // Puntero al hijo izquierdo
    Node* right;   // Puntero al hijo derecho

    // Constructor que inicializa la clave y punteros a null
    explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BinarySearchTree { // Clase BinarySearchTree
private:
    Node* root; // Puntero a la raíz del árbol; null si el árbol está vacío

    // Inserta 'key' en el subárbol cuya raíz es 'node'; devuelve nueva raíz del subárbol.
    Node* insertRec(Node* node, int key);

    // Busca 'key' en el subárbol 'node'; devuelve puntero al nodo si existe o null si no.
    Node* searchRec(Node* node, int key) const;

    // Elimina 'key' del subárbol 'node'; devuelve nueva raíz del subárbol.
    Node* removeRec(Node* node, int key);

    // Devuelve el nodo con la mínima clave en el subárbol 'node' (el más a la izquierda).
    Node* findMin(Node* node) const;

    // Agregan las claves al vector 'out' en el orden correspondiente al recorrido.
    void inorderRec(Node* node, std::vector<int>& out) const;
    void preorderRec(Node* node, std::vector<int>& out) const;
    void postorderRec(Node* node, std::vector<int>& out) const;

    // Imprime visualmente el árbol rotado 90° (derecha arriba).
    void displayRec(Node* node, int depth) const;

    // Libera recursivamente todos los nodos (postorden).
    void freeRec(Node* node);

public:
    //Crea y destruye los árboles
    BinarySearchTree();   // Crea árbol vacío
    ~BinarySearchTree();  // Libera memoria de todos los nodos

    //operaciones CRUD
    void insert(int key);               // Crear: inserta una clave
    bool search(int key) const;         // Leer: ¿existe la clave?
    void update(int oldKey, int newKey);// Actualizar: elimina oldKey e inserta newKey
    void remove(int key);               // Eliminar: borra una clave

    //hace los recorridos
    std::vector<int> inorder() const;   // Inorden: izquierda, raíz, derecha
    std::vector<int> preorder() const;  // Preorden: raíz, izquierda, derecha
    std::vector<int> postorder() const; // Postorden: izquierda, derecha, raíz

    //PARA VER
    void display() const;               // Imprime estructura simple del árbol
};

#endif // BST_H
