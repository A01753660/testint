// Actividad Integral de Grafos
// Construye un grafo dirigido con las ip de la bitacora e imprime la ip del
// nodo con el grado de salida mas alto.
// Equipo 1
// Alan Farid Hernandez Sanmartin - A01753660
// Alejandro Sanchez Calderon - A01754913
// Fecha de creacion/modificacion: 02-12-2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Digraph.h"

using namespace std;

// Bitacora de eventos de red
const string INPUT_FILE = "bitacora_ordenada.csv";

// Número de campos que conforman un evento de la bitacora
const int FIELD_COUNT = 8;

// Struct representing an IP address
struct Ip {
	int o1 = 0;
	int o2 = 0;
	int o3 = 0;
	int o4 = 0;
};

// Struct representing a log event (connection between two nodes)
// ipOrigin: IP of the origin node
// ipDestination: IP of the destination node
struct Event {
	Ip ipOrigin = {};
	Ip ipDestination = {};
};

// Imprime una ip. Si el primer octeto es 0 imprime '-'.
// Parametros:
//   os: flujo de salida.
//   address: ip a imprimir.
// Retorno:
//   El flujo de salida.
ostream& operator<<(ostream &os, const Ip &address) {
	if (address.o1 == 0) {
		os << "-";
	} else {
		os << address.o1 << "." << address.o2 << "." << address.o3 << "."
			<< address.o4;
	}
	return os;
}

// Compara si dos ip son iguales.
// Parametros:
//   ip1: la primera ip.
//   ip2: la segunda ip.
// Retorno:
//   es true si los cuatro octetos son iguales, false si no.
bool operator==(const Ip &ip1, const Ip &ip2) {
	return ip1.o1 == ip2.o1 && ip1.o2 == ip2.o2 && ip1.o3 == ip2.o3
		&& ip1.o4 == ip2.o4;
}

// Convierte un texto "a.b.c.d" en una ip.
// Parametros:
//   text: texto con la ip, o "-" si no hay ip.
// Retorno:
//   La ip leida, o 0.0.0.0 si el texto es "-" o esta vacio.
Ip parseIp(const string &text) {
	Ip result = {0, 0, 0, 0};

	if (text == "-" || text.empty()) {
		return result;
	}

	istringstream stream(text);
	char dot = ' ';
	stream >> result.o1 >> dot >> result.o2 >> dot >> result.o3 >> dot
		>> result.o4;
	return result;
}

// Convierte una línea de la bitacora en un evento.
// Parametros:
//   line: linea de la bitácora.
//   logEvent: evento donde se guardan los datos.
// Retorno:
//   true si la línea tenia los 8 campos, false si no.
bool parseEvent(const string &line, Event &logEvent) {
	istringstream stream(line);
	string fields[FIELD_COUNT] = {};

	for (int i = 0; i < FIELD_COUNT; i++) {
		if (!getline(stream, fields[i], ',')) {
			return false;
		}
	}

	logEvent.ipOrigin = parseIp(fields[2]);
	logEvent.ipDestination = parseIp(fields[5]);

	return true;
}

// Lee la bitacora y agrega un arco de la ip origen a la ip destino por cada
// evento. Los eventos sin ip origen no generan arco.
// Parametros:
//   filename: el nombre de la bitacora.
//   graph: el grafo donde se agregan los arcos.
//   events: cuenta los eventos leidos.
//   skipped: cuenta los eventos sin ip origen.
// Retorno:
//   true si se pudo abrir el archivo, false si no.
bool readGraph(const string &filename, Digraph<Ip> &graph, int &events,
		int &skipped) {
	ifstream file(filename);

	if (!file.is_open()) {
		cerr << "Error: no se pudo abrir el archivo '" << filename << "'\n";
		return false;
	}

	string line = "";
	while (getline(file, line)) {
		Event logEvent = {};
		if (!line.empty() && parseEvent(line, logEvent)) {
			events++;
			if (logEvent.ipOrigin.o1 == 0 || logEvent.ipDestination.o1 == 0) {
				skipped++;
			} else {
				graph.addEdge(logEvent.ipOrigin, logEvent.ipDestination);
			}
		}
	}

	file.close();
	return true;
}

// Construye el grafo y muestra la ip con el grado de salida mas alto.
// Retorno:
//   0 si todo salio bien, 1 si no se pudo leer la bitacora.
int main() {
	Digraph<Ip> graph{};
	int events = 0;
	int skipped = 0;

	cout << "Leyendo bitacora '" << INPUT_FILE << "'...\n";
	if (!readGraph(INPUT_FILE, graph, events, skipped) || events == 0) {
		cout << "No se registraron eventos. Verifica el nombre del archivo.\n";
		return 1;
	}

	cout << "Eventos leidos: " << events << "\n";
	cout << "Eventos sin ip origen (no generan arco): " << skipped << "\n";
	cout << "Nodos en el grafo: " << graph.nodeCount() << "\n";
	cout << "Arcos dirigidos (pares origen-destino distintos): "
		<< graph.edgeCount() << "\n";

	vector<Ip> maxNodes = graph.maxOutDegreeNodes();

	cout << "\nNodo con el grado de salida mas alto:\n";
	for (const auto &node : maxNodes) {
		cout << "  " << node << " (grado de salida: "
			<< graph.outDegree(node) << ")\n";
	}

	return 0;
}
