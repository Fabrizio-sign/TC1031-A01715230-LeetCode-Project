/*
 * LeetCode 102. Binary Tree Level Order Traversal  (Medium)
 * Tipo: Estructura no lineal (árbol binario)
 * https://leetcode.com/problems/binary-tree-level-order-traversal/
 *
 * Autor: Iker Fabrizio Hernández Hernández - A01715230
 * Materia: TC1031
 *
 * Idea: recorrer el árbol por niveles con una cola. En cada vuelta del
 * while se procesan todos los nodos que hay en la cola en ese momento
 * (un nivel completo), se guardan sus valores en un vector y se agregan
 * sus hijos a la cola para el siguiente nivel.
 * Complejidad: tiempo O(n), espacio O(w) con w el ancho máximo del árbol.
 */
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> resultado;

        if (root == nullptr) {
            return resultado;
        }

        queue<TreeNode*> cola;
        cola.push(root);

        while (!cola.empty()) {
            int tam = cola.size();
            vector<int> nivel;

            for (int i = 0; i < tam; i++) {
                TreeNode* actual = cola.front();
                cola.pop();

                nivel.push_back(actual->val);

                if (actual->left != nullptr) {
                    cola.push(actual->left);
                }
                if (actual->right != nullptr) {
                    cola.push(actual->right);
                }
            }

            resultado.push_back(nivel);
        }

        return resultado;
    }
};
