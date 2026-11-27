/*
 * LeetCode 141. Linked List Cycle  (Easy)
 * Tipo: Estructura lineal (lista ligada)
 * https://leetcode.com/problems/linked-list-cycle/
 *
 * Autor: Iker Fabrizio Hernández Hernández - A01715230
 * Materia: TC1031
 *
 * Idea: se recorre la lista y se guarda cada nodo visitado en un
 * unordered_set. Si se llega a un nodo ya guardado, hay un ciclo.
 * Si se llega a nullptr, la lista termina y no hay ciclo.
 * Complejidad: tiempo O(n), espacio O(n).
 */

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    bool hasCycle(ListNode *head) {
        unordered_set<ListNode*> visitados;
        ListNode *actual = head;

        while (actual != nullptr) {
            if (visitados.count(actual) > 0) {
                return true;
            }
            visitados.insert(actual);
            actual = actual->next;
        }
        return false;
    }
};
