/*
 * LeetCode 226. Invert Binary Tree  (Easy)
 * Tipo: Estructura no lineal (árbol binario)
 * https://leetcode.com/problems/invert-binary-tree/
 *
 * Autor: Iker Fabrizio Hernández Hernández - A01715230
 * Materia: TC1031
 *
 * Idea: recorrer el árbol por niveles con una cola. En cada nodo se
 * intercambian sus hijos izquierdo y derecho, y los hijos se agregan a
 * la cola para procesarlos después.
 * Complejidad: tiempo O(n), espacio O(w) con w el ancho máximo del árbol.
 */
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (root == nullptr) {
            return nullptr;
        }

        queue<TreeNode*> cola;
        cola.push(root);

        while (!cola.empty()) {
            TreeNode* actual = cola.front();
            cola.pop();

            swap(actual->left, actual->right);

            if (actual->left != nullptr) {
                cola.push(actual->left);
            }
            if (actual->right != nullptr) {
                cola.push(actual->right);
            }
        }

        return root;
    }
};
