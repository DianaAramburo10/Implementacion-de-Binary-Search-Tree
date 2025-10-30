#include "bst.h"
#include <iostream>
#include <algorithm> 

// Función para imprimir un vector de ints con una etiqueta
static void printVec(const std::vector<int>& v, const std::string& label) {
    std::cout << label << ": ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";
}

int main() {
    // Creamos un BST vacío
    BinarySearchTree bst;

    //Insertar  elementos
    int valores[] = {50, 30, 70, 20, 40, 60, 80, 65};
    std::cout << "Insertando: ";
    for (int x : valores) {
        std::cout << x << " ";
        bst.insert(x); // se insertan en el árbol uno por uno
    }
    std::cout << "\n\n";

    // Mostrar la estructura del árbol 
    bst.display();
    std::cout << "\n";


    // 2) Mostrar recorridos del árbol BST
    // Inorden: produce claves ordenadas de menor a mayor
    printVec(bst.inorder(),   "Inorder   (L, Rz, R)");
    // Preorden: útil para clonar/serializar estructura
    printVec(bst.preorder(),  "Preorder  (Rz, L, R)");
    // Postorden: útil para liberar memoria (padres después de hijos)
    printVec(bst.postorder(), "Postorder (L, R, Rz)");
    std::cout << "\n";

    
    //Búsquedas de claves
    int buscarOk = 40; // existe
    int buscarNo = 99; // no existe
    std::cout << "Buscar " << buscarOk << ": "
              << (bst.search(buscarOk) ? "ENCONTRADO" : "NO") << "\n";
    std::cout << "Buscar " << buscarNo << ": "
              << (bst.search(buscarNo) ? "ENCONTRADO" : "NO") << "\n\n";

    //Eliminar un nodo hoja (sin hijos): 20
    std::cout << "Eliminar hoja (20):\n";
    bst.remove(20);
    bst.display();
    printVec(bst.inorder(), "Inorder tras eliminar 20");
    std::cout << "\n";

    //Eliminar un nodo con un solo hijo:
    // En este árbol, 60 tiene como hijo derecho a 65
    std::cout << "Eliminar nodo con un hijo (60):\n";
    bst.remove(60);
    bst.display();
    printVec(bst.inorder(), "Inorder tras eliminar 60");
    std::cout << "\n";

    //Eliminar un nodo con dos hijos:
    //70 (después de lo anterior) tiene hijos 65 y 80
    std::cout << "Eliminar nodo con dos hijos (70):\n";
    bst.remove(70);
    bst.display();
    printVec(bst.inorder(), "Inorder tras eliminar 70");
    std::cout << "\n";

    // 7) Actualizar una clave: 40 -> 45
    // (Implementado como remove(40) + insert(45))
    
    std::cout << "Actualizar clave 40 -> 45:\n";
    bst.update(40, 45);
    bst.display();
    printVec(bst.inorder(), "Inorder tras update 40->45");
    std::cout << "\n";

    // Búsqueda final para verificar la actualización
    std::cout << "Buscar 40: " << (bst.search(40) ? "ENCONTRADO" : "NO") << "\n";
    std::cout << "Buscar 45: " << (bst.search(45) ? "ENCONTRADO" : "NO") << "\n";

    return 0; // Fin del programa
}
