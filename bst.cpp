#include "bst.h"
#include <iomanip> // (opcional) para futuros formatos; aquí no es estrictamente necesario


// Inicializa la raíz en null (árbol vacío)
BinarySearchTree::BinarySearchTree() : root(nullptr) {}

// Libera toda la memoria recorriendo recursivamente y borrando nodos
BinarySearchTree::~BinarySearchTree() {
    freeRec(root);
}

//MÉTODOS
// Inserta una clave en el BST llamando al helper recursivo
void BinarySearchTree::insert(int key) {
    root = insertRec(root, key);
}

// Busca la clave y devuelve true/false según exista
bool BinarySearchTree::search(int key) const {
    return searchRec(root, key) != nullptr;
}

// Actualiza una clave: estrategia simple y segura para mantener propiedad BST
// 1) elimina oldKey (si no existe, no hace nada)
// 2) inserta newKey
void BinarySearchTree::update(int oldKey, int newKey) {
    root = removeRec(root, oldKey);
    root = insertRec(root, newKey);
}

// Elimina la clave del árbol
void BinarySearchTree::remove(int key) {
    root = removeRec(root, key);
}

// Devuelve un vector con recorrido inorden (claves ordenadas de menor a mayor)
std::vector<int> BinarySearchTree::inorder() const {
    std::vector<int> res;
    inorderRec(root, res);
    return res;
}

// Devuelve un vector con recorrido preorden
std::vector<int> BinarySearchTree::preorder() const {
    std::vector<int> res;
    preorderRec(root, res);
    return res;
}

// Devuelve un vector con recorrido postorden
std::vector<int> BinarySearchTree::postorder() const {
    std::vector<int> res;
    postorderRec(root, res);
    return res;
}

// Muestra el árbol en texto
void BinarySearchTree::display() const {
    if (!root) {
        std::cout << "[árbol vacío]\n";
        return;
    }
    std::cout << "Estructura del BST:\n";
    displayRec(root, 0);
}

// Helpers

// Inserta 'key' en el subárbol 'node' y retorna la nueva raíz de ese subárbol.
// Casos:
// - Si node es null, creamos un nuevo nodo y lo devolvemos.
// - Si key < node->key, insertamos en la izquierda.
// - Si key > node->key, insertamos en la derecha.
// - Si key == node->key, NO insertamos (política: ignorar duplicados).
Node* BinarySearchTree::insertRec(Node* node, int key) {
    if (!node) return new Node(key);
    if (key < node->key) {
        node->left = insertRec(node->left, key);
    } else if (key > node->key) {
        node->right = insertRec(node->right, key);
    } else {
        //Duplicado, no hacer nada
    }
    return node;
}

// Busca 'key' en el subárbol 'node'.
// - Si node es null, no existe.
// - Si encontramos la clave, devolvemos el nodo.
// - Si key < node->key, seguir por izquierda; si no, por derecha.
Node* BinarySearchTree::searchRec(Node* node, int key) const {
    if (!node) return nullptr;
    if (key == node->key) return node;
    if (key < node->key) return searchRec(node->left, key);
    return searchRec(node->right, key);
}

// Devuelve el nodo con menor clave en el subárbol 'node' (ir siempre a la izquierda).
Node* BinarySearchTree::findMin(Node* node) const {
    if (!node) return nullptr;
    while (node->left) node = node->left;
    return node;
}

// Elimina 'key' del subárbol 'node'.
// Casos al encontrar la clave:
// 1) Nodo hoja: se borra y se retorna null.
// 2) Nodo con un hijo: se conecta el hijo con el padre y se borra el nodo.
// 3) Nodo con dos hijos: se reemplaza la clave por el sucesor inorden (mínimo del derecho),
//    y se elimina el sucesor del subárbol derecho.
Node* BinarySearchTree::removeRec(Node* node, int key) {
    if (!node) return nullptr;

    if (key < node->key) {
        node->left = removeRec(node->left, key);
    } else if (key > node->key) {
        node->right = removeRec(node->right, key);
    } else {
        // --- Encontramos el nodo a eliminar ---
        // Caso 1: sin hijos
        if (!node->left && !node->right) {
            delete node;
            return nullptr;
        }
        // Caso 2a: solo hijo derecho
        else if (!node->left) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        // Caso 2b: solo hijo izquierdo
        else if (!node->right) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        // Caso 3: dos hijos
        else {
            // Tomamos el sucesor inorden (mínimo del subárbol derecho)
            Node* succ = findMin(node->right);
            // Copiamos su clave al nodo actual
            node->key = succ->key;
            // Eliminamos el sucesor del subárbol derecho
            node->right = removeRec(node->right, succ->key);
        }
    }
    return node;
}

// Recorre en inorden: izquierda -> raíz -> derecha
void BinarySearchTree::inorderRec(Node* node, std::vector<int>& out) const {
    if (!node) return;
    inorderRec(node->left, out);
    out.push_back(node->key);
    inorderRec(node->right, out);
}

// Recorre en preorden: raíz -> izquierda -> derecha
void BinarySearchTree::preorderRec(Node* node, std::vector<int>& out) const {
    if (!node) return;
    out.push_back(node->key);
    preorderRec(node->left, out);
    preorderRec(node->right, out);
}

// Recorre en postorden: izquierda -> derecha -> raíz
void BinarySearchTree::postorderRec(Node* node, std::vector<int>& out) const {
    if (!node) return;
    postorderRec(node->left, out);
    postorderRec(node->right, out);
    out.push_back(node->key);
}

// Imprime el árbol rotado: primero el subárbol derecho (arriba), luego el nodo, luego el izquierdo.
// 'depth' controla la indentación (cuántos niveles de sangría).
void BinarySearchTree::displayRec(Node* node, int depth) const {
    if (!node) return;

    // 1) Mostrar derecha (visualmente arriba)
    displayRec(node->right, depth + 1);

    // 2) Imprimir el nodo con indentación según la profundidad
    for (int i = 0; i < depth; ++i) std::cout << "    ";
    std::cout << node->key << "\n";

    // 3) Mostrar izquierda (visualmente abajo)
    displayRec(node->left, depth + 1);
}

// Libera memoria de todo el subárbol (postorden para evitar usar punteros colgantes)
void BinarySearchTree::freeRec(Node* node) {
    if (!node) return;
    freeRec(node->left);
    freeRec(node->right);
    delete node;
}
