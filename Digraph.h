// Grafo dirigido implementado con lista de adyacencia.
// Basado en el codigo para la actividad.
// Equipo 1
// Alan Farid Hernandez Sanmartin - A01753660
// Alejandro Sanchez Calderon - A01754913
// Fecha: 02-12-2026

#ifndef DIGRAPH_H_INCLUDED
#define DIGRAPH_H_INCLUDED

#include <iostream>
#include <vector>
#include <algorithm>

using std::vector;
using std::cout;
using std::pair;

/**
* DiGraph implementation using an adjacency list
**/
template <typename T>
class Digraph {
private:
	// Vector of vectors containing each nodes' neighbors
	vector<pair<T, vector<T>>> adjacency{};

	// Returns the numeric index of a value
	// or -1 if value is not found
	int getNodeIndex(T node) {
		int index{0};
		for (const auto &entry : adjacency) {
			if (node == entry.first) {
				return index;
			}
			++index;
		}
		return -1;
	}

public:
	// Adds a new node to the Digraph if the value isn't
	// in the DiGraph yet
	// Returns true if the insertion was made or false otherwise
	bool addNode(T node) {
		if (getNodeIndex(node) == -1) {
			adjacency.push_back(pair{node, vector<T>{}});
			return true;
		}
		return false;
	}

	// Adds a new edge connecting src to dst
	// If either src or dst is not yet a node in the graph,
	// it adds it first
	void addEdge(T src, T dst) {
		int srcIndex{getNodeIndex(src)};
		if (srcIndex == -1) {
			addNode(src);
			srcIndex = adjacency.size() - 1;
		}
		addNode(dst);
		vector<T> &neighbors = adjacency[srcIndex].second;
		if (std::find(neighbors.begin(), neighbors.end(), dst) == neighbors.end()) {
			neighbors.push_back(dst);
		}
	}

	// Regresa el número de nodos.
	// Retorno:
	//	Cantidad de nodos del grafo.
	int nodeCount() {
		return adjacency.size();
	}

	// Regresa el numero de arcos.
	// Retorno:
	//	Suma de los vecinos de todos los nodos.
	int edgeCount() {
		int total{0};
		for (const auto &entry : adjacency) {
			total += entry.second.size();
		}
		return total;
	}

	// Regresa el grado de salida de un nodo.
	// Parametros:
	//	node: el nodo a consultar.
	// Retorno:
	//	Número de vecinos del nodo, o -1 si no existe.
	int outDegree(T node) {
		int index{getNodeIndex(node)};
		if (index == -1) {
			return -1;
		}
		return adjacency[index].second.size();
	}

	// Busca los nodos con el grado de salida mas alto.
	// Retorno:
	//	Vector con los nods de grado maximo (varios si hay empate).
	vector<T> maxOutDegreeNodes() {
		vector<T> result{};
		int maxDegree{-1};
		for (const auto &entry : adjacency) {
			int degree = entry.second.size();
			if (degree > maxDegree) {
				maxDegree = degree;
				result.clear();
				result.push_back(entry.first);
			} else if (degree == maxDegree) {
				result.push_back(entry.first);
			}
		}
		return result;
	}

	// Pretty print for the adjacency list
	void print() {
		for (const auto &entry : adjacency) {
			cout << entry.first << ": ";
			for (const auto &neighbor : entry.second) {
				cout << neighbor << " | ";
			}
			cout << "\n";
		}
	}
};

#endif
