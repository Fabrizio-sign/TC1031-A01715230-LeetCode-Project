/*
 * LeetCode 561. Array Partition  (Easy)
 * Tipo: Algoritmo de ordenamiento
 * https://leetcode.com/problems/array-partition/
 *
 * Autor: Iker Fabrizio Hernández Hernández - A01715230
 * Materia: TC1031
 *
 * Idea: se ordena el arreglo con merge sort. Al estar ordenado, el menor
 * de cada pareja queda en las posiciones pares (0, 2, 4, ...) y se suman.
 * Complejidad: tiempo O(n log n), espacio extra O(n).
 */
class Solution {
public:
    void mezclar(vector<int>& v, int izq, int medio, int der) {
        vector<int> temp;
        int i = izq;
        int j = medio + 1;

        while (i <= medio && j <= der) {
            if (v[i] <= v[j]) {
                temp.push_back(v[i]);
                i++;
            } else {
                temp.push_back(v[j]);
                j++;
            }
        }
        while (i <= medio) {
            temp.push_back(v[i]);
            i++;
        }
        while (j <= der) {
            temp.push_back(v[j]);
            j++;
        }
        for (int k = 0; k < temp.size(); k++) {
            v[izq + k] = temp[k];
        }
    }

    void mergeSort(vector<int>& v, int izq, int der) {
        if (izq >= der) {
            return;
        }
        int medio = izq + (der - izq) / 2;
        mergeSort(v, izq, medio);
        mergeSort(v, medio + 1, der);
        mezclar(v, izq, medio, der);
    }

    int arrayPairSum(vector<int>& nums) {
        mergeSort(nums, 0, (int)nums.size() - 1);
        int suma = 0;
        for (int i = 0; i < nums.size(); i += 2) {
            suma += nums[i];
        }
        return suma;
    }
};
