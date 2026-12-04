# TC1031-A01715230-LeetCode

**Alumno:** Iker Fabrizio Hernández Hernández
**Matrícula:** A01715230
**Materia:** TC1031 – Programación de estructuras de datos y algoritmos fundamentales
**Lenguaje:** C++

Este repositorio contiene tres problemas de LeetCode resueltos, uno por cada tipo pedido en la actividad: un algoritmo de ordenamiento, una estructura lineal y una estructura no lineal. Cada problema incluye su explicación, su código, el enlace a la solución enviada a LeetCode y un video explicándolo.

## Resumen

| # | Problema | Tipo | Dificultad | Código | Solución en LeetCode | Video |
|---|----------|------|------------|--------|----------------------|-------|
| 561 | [Array Partition](https://leetcode.com/problems/array-partition/) | Algoritmo de ordenamiento | Easy | [561-array-partition.cpp](561-array-partition.cpp) | [Ver envío](https://leetcode.com/problems/array-partition/submissions/2204189225/) | [Ver video](https://drive.google.com/file/d/1yN5-lehNiNkkoQq7XAggoHenYiMVu-m7/view?usp=sharing) |
| 141 | [Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) | Estructura lineal (lista ligada) | Easy | [141-linked-list-cycle.cpp](141-linked-list-cycle.cpp) | [Ver envío](https://leetcode.com/problems/linked-list-cycle/submissions/2204190576/) | [Ver video](https://drive.google.com/file/d/1dqSV_NBBGnFM6BfNrCf2EUtv7D6i-SOS/view?usp=sharing) |
| 102 | [Binary Tree Level Order Traversal](https://leetcode.com/problems/binary-tree-level-order-traversal/) | Estructura no lineal (árbol binario) | Medium | [102-binary-tree-level-order-traversal.cpp](102-binary-tree-level-order-traversal.cpp) | [Ver envío](https://leetcode.com/problems/binary-tree-level-order-traversal/submissions/2208220014/) | [Ver video](https://drive.google.com/file/d/1NdaARbaYaZb0HnN7b-iB4TaSZZ850VMO/view?usp=sharing) |

---

## Videos

Cada video dura máximo 3 minutos, está alojado en Google Drive y explica el problema, la teoría de la estructura o algoritmo usado, el código y la ejecución en LeetCode con todos los casos de prueba aprobados.

| # | Problema | Tema del video | Enlace |
|---|----------|----------------|--------|
| 561 | Array Partition | Algoritmo de ordenamiento (merge sort) | [Ver video](https://drive.google.com/file/d/1yN5-lehNiNkkoQq7XAggoHenYiMVu-m7/view?usp=sharing) |
| 141 | Linked List Cycle | Estructura lineal (lista ligada) | [Ver video](https://drive.google.com/file/d/1dqSV_NBBGnFM6BfNrCf2EUtv7D6i-SOS/view?usp=sharing) |
| 102 | Binary Tree Level Order Traversal | Estructura no lineal (árbol binario) | [Ver video](https://drive.google.com/file/d/1NdaARbaYaZb0HnN7b-iB4TaSZZ850VMO/view?usp=sharing) |

---

## 1. 561. Array Partition (ordenamiento)

**Enunciado:** dado un arreglo de `2n` enteros, hay que formarlos en `n` parejas de modo que la suma del **menor** de cada pareja sea lo más grande posible, y devolver esa suma.

**Idea:** para no desperdiciar números grandes, conviene emparejar números que sean cercanos entre sí. Si se ordena el arreglo de menor a mayor y se forman parejas consecutivas, el menor de cada pareja queda en las posiciones pares (0, 2, 4…). Basta sumar esos valores. El ordenamiento se programó con **merge sort**: se divide el arreglo a la mitad, se ordena cada mitad de forma recursiva y luego se mezclan las dos mitades ya ordenadas.

**Ejemplo:** `[1,4,3,2]` → ordenado `[1,2,3,4]` → posiciones 0 y 2 valen 1 y 3 → resultado **4**.

**Complejidad:** tiempo O(n log n) por el merge sort, espacio extra O(n) por los arreglos temporales de la mezcla.

**Código:** [561-array-partition.cpp](561-array-partition.cpp)

```cpp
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
```

**Resultado en LeetCode:** Accepted, 85/85 casos de prueba.
**Solución enviada:** [Ver envío](https://leetcode.com/problems/array-partition/submissions/2204189225/)
**Video:** [Ver video](https://drive.google.com/file/d/1yN5-lehNiNkkoQq7XAggoHenYiMVu-m7/view?usp=sharing)

---

## 2. 141. Linked List Cycle (estructura lineal)

**Enunciado:** dada la cabeza (`head`) de una lista ligada, determinar si la lista tiene un ciclo, es decir, si algún nodo apunta de regreso a un nodo anterior.

**Idea:** se recorre la lista nodo por nodo y se guarda cada nodo visitado en un conjunto (`unordered_set`). Si se llega a un nodo que ya estaba guardado, la lista regresó a un nodo anterior, así que hay un ciclo y se devuelve `true`. Si el recorrido llega a `nullptr`, la lista termina y se devuelve `false`.

**Ejemplo:** `[1]` sin ciclo → se guarda el nodo 1 en el conjunto, el siguiente es `nullptr`, el ciclo `while` termina → resultado **false**.

**Complejidad:** tiempo O(n), espacio O(n) por el conjunto de nodos visitados.

**Código:** [141-linked-list-cycle.cpp](141-linked-list-cycle.cpp)

```cpp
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
```

**Resultado en LeetCode:** Accepted, 29/29 casos de prueba.
**Solución enviada:** [Ver envío](https://leetcode.com/problems/linked-list-cycle/submissions/2204190576/)
**Video:** [Ver video](https://drive.google.com/file/d/1dqSV_NBBGnFM6BfNrCf2EUtv7D6i-SOS/view?usp=sharing)

---

## 3. 102. Binary Tree Level Order Traversal (estructura no lineal)

**Enunciado:** dada la raíz (`root`) de un árbol binario, hay que devolver los valores de sus nodos recorridos por niveles, de izquierda a derecha y de arriba hacia abajo, agrupados en un vector por cada nivel.

**Idea:** se recorre el árbol con una cola (BFS). Se mete la raíz a la cola y, mientras la cola tenga nodos, se toma la cantidad de nodos que hay en ese momento: son exactamente los de un nivel. Se sacan uno por uno, se guarda su valor en el vector del nivel y se meten sus hijos a la cola para el siguiente nivel. Al terminar el nivel, su vector se agrega al resultado.

**Ejemplo:** `[3,9,20,null,null,15,7]` → nivel 0: `[3]`, nivel 1: `[9,20]`, nivel 2: `[15,7]` → resultado **[[3],[9,20],[15,7]]**. Con `[]` se devuelve `[]`.

**Complejidad:** tiempo O(n), porque se visita cada nodo una vez. Espacio O(w), donde w es el ancho máximo del árbol, por los nodos que guarda la cola.

**Código:** [102-binary-tree-level-order-traversal.cpp](102-binary-tree-level-order-traversal.cpp)

```cpp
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
```

**Resultado en LeetCode:** Accepted, 35/35 casos de prueba.
**Solución enviada:** [Ver envío](https://leetcode.com/problems/binary-tree-level-order-traversal/submissions/2208220014/)
**Video:** [Ver video](https://drive.google.com/file/d/1NdaARbaYaZb0HnN7b-iB4TaSZZ850VMO/view?usp=sharing)

---

## Competencias y evidencias

### SICT0301: las soluciones pasan todas las pruebas

Cada solución se envió a LeetCode y pasa todos los casos de prueba de la plataforma. En cada video se muestra el Submit con el resultado Accepted.

| Problema | Resultado en LeetCode | Evidencia |
|----------|-----------------------|-----------|
| 561. Array Partition | Accepted, 85/85 casos | [Envío](https://leetcode.com/problems/array-partition/submissions/2204189225/) y [video](https://drive.google.com/file/d/1yN5-lehNiNkkoQq7XAggoHenYiMVu-m7/view?usp=sharing) |
| 141. Linked List Cycle | Accepted, 29/29 casos | [Envío](https://leetcode.com/problems/linked-list-cycle/submissions/2204190576/) y [video](https://drive.google.com/file/d/1dqSV_NBBGnFM6BfNrCf2EUtv7D6i-SOS/view?usp=sharing) |
| 102. Binary Tree Level Order Traversal | Accepted, 35/35 casos | [Envío](https://leetcode.com/problems/binary-tree-level-order-traversal/submissions/2208220014/) y [video](https://drive.google.com/file/d/1NdaARbaYaZb0HnN7b-iB4TaSZZ850VMO/view?usp=sharing) |

### SICT0302: algoritmo o estructura adecuados

En cada problema se eligió el algoritmo o la estructura adecuada y se explicó por qué.

| Problema | Algoritmo o estructura elegida | Por qué es adecuada |
|----------|-------------------------------|---------------------|
| 561 | Merge sort | Ordenar el arreglo permite emparejar números consecutivos y sumar las posiciones pares. Merge sort garantiza O(n log n) sin importar cómo vengan los datos. |
| 141 | Lista ligada recorrida con un `unordered_set` auxiliar | La lista ligada es la estructura lineal del problema. El set recuerda los nodos visitados con búsqueda O(1) promedio y detecta el ciclo al repetir un nodo. Tiempo O(n), espacio O(n). |
| 102 | Árbol binario recorrido por niveles con una cola | El árbol es la estructura no lineal. La cola permite visitar nivel por nivel y, como en cada vuelta se procesan justo los nodos de un nivel, se pueden agrupar sus valores. Tiempo O(n), espacio O(w). |

### SICT0303: fundamentos teóricos explicados

En cada video se explican los fundamentos teóricos de lo que se usó.

| Tema | Fundamento explicado en el video |
|------|----------------------------------|
| Ordenamiento (561) | Divide y vencerás: dividir, ordenar de forma recursiva y mezclar. Complejidad O(n log n) y espacio extra O(n). |
| Estructura lineal (141) | La lista ligada: nodos con valor y puntero `next`, recorrido en orden. El `unordered_set` como tabla hash auxiliar. Detección de ciclos. |
| Estructura no lineal (102) | El árbol binario: nodos con hasta dos hijos. La cola FIFO y el recorrido por niveles (BFS). Complejidad O(n) y espacio O(w). |
