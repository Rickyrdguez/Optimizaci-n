/*
 * GRAFO.CPP - Plantilla para la implementacin de la clase GRAFOS
 *
 *
 * Autores : Antonio Sedeno Noda, Sergio Alonso
 * Cursos   : 2012-2021
 */

#include "grafo.h"
#include <iostream>
#include <vector>

using namespace std;

void GRAFO ::destroy() {
  for (unsigned i = 0; i < n; i++) {
    LS[i].clear();
    if (dirigido == 1) LP[i].clear();
  }
  LS.clear();
  if (dirigido == 1) LP.clear();
}

void GRAFO ::build(char nombrefichero[85], int& errorapertura) {
  ElementoLista dummy;
  ifstream textfile;
  textfile.open(nombrefichero);
  if (textfile.is_open()) {
    unsigned i, j, k;
    // leemos por conversion implicita el numero de nodos, arcos y el atributo
    // dirigido
    textfile >> (unsigned&)n >> (unsigned&)m >> (unsigned&)dirigido;
    // los nodos internamente se numeran desde 0 a n-1
    // creamos las n listas de sucesores
    LS.resize(n);

    // leemos los m arcos
    for (k = 0; k < m; k++) {
      textfile >> (unsigned&)i >> (unsigned&)j >> (int&)dummy.c;
      // damos los valores a dummy.j y dummy.c
      dummy.j = j - 1;  // Ajustamos porque en el txt los nodos empiezan en 1, y
                        // en C++ en 0

      // situamos en la posici�n del nodo i a dummy mediante push_back
      LS[i - 1].push_back(dummy);

      // pendiente de hacer un segundo push_back si es no dirigido. O no.
      if (dirigido == 0 && i != j) {
        ElementoLista dummy2;
        dummy2.j = i - 1;
        dummy2.c = dummy.c;
        LS[j - 1].push_back(dummy2);
      }
    }

    // pendiente la construcci�n de LP, si es dirigido
    if (dirigido == 1) {
      ListaPredecesores();
    }

    // pendiente del valor a devolver en errorapertura
    errorapertura = 0;  // 0 significa que no hubo error
    textfile.close();
  } else {
    errorapertura = 1;  // 1 significa que hubo un error al abrir
  }
}

GRAFO::~GRAFO() { destroy(); }

GRAFO::GRAFO(char nombrefichero[85], int& errorapertura) {
  build(nombrefichero, errorapertura);
}

void GRAFO::actualizar(char nombrefichero[85], int& errorapertura) {
  // Limpiamos la memoria dinamica asumida en la carga previa, como el
  // destructor
  destroy();
  // Leemos del fichero y actualizamos G con nuevas LS y, en su caso, LP
  build(nombrefichero, errorapertura);
}

unsigned GRAFO::Es_dirigido() { return dirigido; }

void GRAFO::Info_Grafo() {
  cout << "El grafo es " << (dirigido == 1 ? "dirigido" : "no dirigido")
       << endl;
  cout << "Tiene " << n << " nodos y " << m
       << (dirigido == 1 ? " arcos" : " aristas") << endl;
}

void Mostrar_Lista(vector<LA_nodo> L) {
  for (unsigned i = 0; i < L.size(); i++) {
    cout << "[" << i + 1
         << "] : ";  // Se suma 1 al mostrar para que el usuario lo vea desde 1
    for (unsigned j = 0; j < L[i].size(); j++) {
      cout << L[i][j].j + 1 << " (" << L[i][j].c << ") ";
    }
    cout << endl;
  }
}

void GRAFO ::Mostrar_Listas(int l) {
  if (l == 0 || l == 1) {
    Mostrar_Lista(LS);
  } else if (l == -1) {
    Mostrar_Lista(LP);
  }
}

void GRAFO::ListaPredecesores()  // Recorre la lista de sucesores LS para
                                 // construir la de predecesores, LP
{
  LP.resize(n);  // Preparamos el tamaño del vector
  for (unsigned i = 0; i < n; i++) {
    for (unsigned j = 0; j < LS[i].size(); j++) {
      ElementoLista dummy;
      dummy.j = i;           // Ahora 'i' es el predecesor
      dummy.c = LS[i][j].c;  // El coste se mantiene
      LP[LS[i][j].j].push_back(
          dummy);  // Lo guardamos en la posición del nodo destino
    }
  }
}

void GRAFO::dfs_cc(
    unsigned i,
    vector<bool>& visitado)  // Este recorrido esta� hecho adhoc para mostrar el
                             // ritmo de nodos visitados, para su uso en la
                             // construccion de Componentes Conexas
{
  visitado[i] = true;
  cout << i + 1;  // Imprimimos el nodo (sumando 1)
  for (unsigned j = 0; j < LS[i].size(); j++) {
    if (!visitado[LS[i][j].j]) {
      cout << ", ";
      dfs_cc(LS[i][j].j, visitado);  // Llamada recursiva
    }
  }
}

void GRAFO::ComponentesConexas() {
  unsigned i = 0, componentesconexas = 0;
  vector<bool> visitado(n, false);

  while (i < n) {
    if (!visitado[i]) {  // Si encontramos un nodo no visitado, es una nueva
                         // componente
      componentesconexas++;
      cout << "Componente Conexa " << componentesconexas << " : { ";
      dfs_cc(i, visitado);  // Exploramos todo lo conectado a este nodo
      cout << " }" << endl;
    }
    i++;
  }
}

void GRAFO::dfs_cfc(
    unsigned i,
    vector<bool>& visitado)  // Este recorrido esta� hecho adhoc para mostrar el
                             // ritmo de nodos visitados, para su uso en la
                             // construccion de Componentes fuertemente Conexas
{
  visitado[i] = true;
  cout << i + 1;
  for (unsigned j = 0; j < LP[i].size();
       j++) {  // ATENCIÓN: Se usa LP (Lista de Predecesores)
    if (!visitado[LP[i][j].j]) {
      cout << ", ";
      dfs_cfc(LP[i][j].j, visitado);
    }
  }
}

void GRAFO::dfs_postnum(
    unsigned i, vector<bool>& visitado, vector<unsigned>& postnum,
    unsigned& postnum_ind)  // Este recorrido esta� hecho adhoc para
                            // calcular el orden postnumeraci�n de los nodos
{
  visitado[i] = true;
  for (unsigned j = 0; j < LS[i].size(); j++) {
    if (!visitado[LS[i][j].j]) {
      dfs_postnum(LS[i][j].j, visitado, postnum, postnum_ind);
    }
  }
  postnum[postnum_ind--] =
      i;  // Cuando ya no puede avanzar más, lo anota en postnum
}

void GRAFO::ComponentesFuertementeConexas() {
  unsigned i = 0, postnum_ind, componentesfuertementeconexas = 0;
  vector<bool> visitado(n, false);
  vector<unsigned> postnum(n, UERROR);
  postnum_ind = n - 1;

  // 1ª Pasada: Calcular el orden de finalización (postnum)
  while (i < n) {
    if (!visitado[i]) {
      dfs_postnum(i, visitado, postnum, postnum_ind);
    }
    i++;
  }

  // 2ª Pasada: Recorrer el grafo invertido (usando LP) según el orden de
  // postnum
  visitado.assign(n, false);  // Reiniciamos los visitados
  i = 0;
  while (i < n) {
    if (!visitado[postnum[i]]) {
      componentesfuertementeconexas++;
      cout << "Componente Fuertemente Conexa " << componentesfuertementeconexas
           << " : { ";
      dfs_cfc(postnum[i], visitado);
      cout << " }" << endl;
    }
    i++;
  }
}

  void GRAFO::ArbolGeneradorMinimo_Prim() {
  if (dirigido == 1) {
    cout << "Error: El algoritmo de Prim solo es aplicable a grafos no dirigidos." << endl;
    return;
  }

  vector<int> coste(n, maxint); 
  vector<unsigned> pred(n, UERROR);
  vector<bool> en_M(n, false);
  int coste_total = 0;

  unsigned inicio = 0; 
  coste[inicio] = 0;
  pred[inicio] = inicio;

  cout << "Aristas del Arbol Generador Minimo (Prim):" << endl;

  for (unsigned i = 0; i < n; ++i) {
    int min_coste = maxint;
    unsigned u = UERROR;

    for (unsigned j = 0; j < n; ++j) {
      if (!en_M[j] && coste[j] < min_coste) {
        min_coste = coste[j];
        u = j;
      }
    }

    if (u == UERROR) {
      cout << "El grafo no es conexo. No se puede construir un arbol que abarque todos los nodos." << endl;
      break; 
    }

    en_M[u] = true;

    if (u != inicio) {
      coste_total += coste[u];
      cout << "Arista (" << pred[u] + 1 << ", " << u + 1 << ") - Coste: " << coste[u] << endl;
    }

    for (unsigned k = 0; k < LS[u].size(); ++k) {
      unsigned j = LS[u][k].j;
      int peso = LS[u][k].c;

      if (!en_M[j] && peso < coste[j]) {
        coste[j] = peso; 
        pred[j] = u;     
      }
    }
  }

  cout << "-> Coste total del MST: " << coste_total << endl;
}