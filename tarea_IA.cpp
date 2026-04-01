#include <iostream>
#include <vector>
using namespace std;


const int N = 3;
const int K = 3;

char VACIO = '_';
char HUMANO = 'X';
char MAQUINA = 'O';

struct Jugada {
	int fila;
	int col;

	Jugada(int f = -1, int c = -1) {
		fila = f;
		col = c;
	}
};

struct Nodo {
	char tablero[N][N];
	char jugador;
	int nivel;
	int valorMinimax;
	Jugada jugadaQueTrajo;
	vector<Nodo*> hijos;
	bool esHoja;

	Nodo(char t[N][N], char jug, int niv, Jugada jugada = Jugada(-1, -1)) {
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < N; j++) {
				tablero[i][j] = t[i][j];
			}
		}
		jugador = jug;
		nivel = niv;
		valorMinimax = 0;
		jugadaQueTrajo = jugada;
		esHoja = false;
	}

	~Nodo() {
		for (int i = 0; i < (int)hijos.size(); i++) {
			delete hijos[i];
		}
	}
};


void copiarTablero(char origen[N][N], char destino[N][N]) {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			destino[i][j] = origen[i][j];
		}
	}
}

void iniciarTablero(char tablero[N][N]) {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			tablero[i][j] = VACIO;
		}
	}
}

void mostrarTablero(char tablero[N][N]) {
	cout << "\n   ";
	for (int j = 0; j < N; j++) {
		cout << j << " ";
	}
	cout << "\n";

	for (int i = 0; i < N; i++) {
		cout << i << "  ";
		for (int j = 0; j < N; j++) {
			cout << tablero[i][j] << " ";
		}
		cout << "\n";
	}
	cout << "\n";
}

bool jugar(char tablero[N][N], int fila, int col, char jugador) {
	if (fila < 0 || fila >= N || col < 0 || col >= N) return false;
	if (tablero[fila][col] != VACIO) return false;

	tablero[fila][col] = jugador;
	return true;
}

bool tableroLleno(char tablero[N][N]) {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (tablero[i][j] == VACIO) return false;
		}
	}
	return true;
}

bool ganadorJugador(char tablero[N][N], char jugador) {
	// horizontal
	for (int i = 0; i < N; i++) {
		for (int inicio = 0; inicio <= N - K; inicio++) {
			bool gana = true;
			for (int d = 0; d < K; d++) {
				if (tablero[i][inicio + d] != jugador) {
					gana = false;
					break;
				}
			}
			if (gana) return true;
		}
	}

	// vertical
	for (int j = 0; j < N; j++) {
		for (int inicio = 0; inicio <= N - K; inicio++) {
			bool gana = true;
			for (int d = 0; d < K; d++) {
				if (tablero[inicio + d][j] != jugador) {
					gana = false;
					break;
				}
			}
			if (gana) return true;
		}
	}

	// diagonal 1
	for (int i = 0; i <= N - K; i++) {
		for (int j = 0; j <= N - K; j++) {
			bool gana = true;
			for (int d = 0; d < K; d++) {
				if (tablero[i + d][j + d] != jugador) {
					gana = false;
					break;
				}
			}
			if (gana) return true;
		}
	}

	// Diagonal 2
	for (int i = 0; i <= N - K; i++) {
		for (int j = K - 1; j < N; j++) {
			bool gana = true;
			for (int d = 0; d < K; d++) {
				if (tablero[i + d][j - d] != jugador) {
					gana = false;
					break;
				}
			}
			if (gana) return true;
		}
	}

	return false;
}

bool empate(char tablero[N][N]) {
	if (ganadorJugador(tablero, HUMANO)) return false;
	if (ganadorJugador(tablero, MAQUINA)) return false;
	return tableroLleno(tablero);
}

vector<Jugada> getJugadasValidas(char tablero[N][N]) {
	vector<Jugada> jugadas;

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (tablero[i][j] == VACIO) {
				jugadas.push_back(Jugada(i, j));
			}
		}
	}

	return jugadas;
}

int contarPosibilidades(char tablero[N][N], char jugador, char rival) {
	int total = 0;

	//horizontal
	for (int i = 0; i < N; i++) {
		for (int inicio = 0; inicio <= N - K; inicio++) {
			bool bloqueada = false;
			for (int d = 0; d < K; d++) {
				if (tablero[i][inicio + d] == rival) {
					bloqueada = true;
					break;
				}
			}
			if (!bloqueada) total++;
		}
	}

	//vertical
	for (int j = 0; j < N; j++) {
		for (int inicio = 0; inicio <= N - K; inicio++) {
			bool bloqueada = false;
			for (int d = 0; d < K; d++) {
				if (tablero[inicio + d][j] == rival) {
					bloqueada = true;
					break;
				}
			}
			if (!bloqueada) total++;
		}
	}

	//diagonal 1
	for (int i = 0; i <= N - K; i++) {
		for (int j = 0; j <= N - K; j++) {
			bool bloqueada = false;
			for (int d = 0; d < K; d++) {
				if (tablero[i + d][j + d] == rival) {
					bloqueada = true;
					break;
				}
			}
			if (!bloqueada) total++;
		}
	}

	//diagonal 2 
	for (int i = 0; i <= N - K; i++) {
		for (int j = K - 1; j < N; j++) {
			bool bloqueada = false;
			for (int d = 0; d < K; d++) {
				if (tablero[i + d][j - d] == rival) {
					bloqueada = true;
					break;
				}
			}
			if (!bloqueada) total++;
		}
	}

	return total;
}

int evaluarTablero(char tablero[N][N]) {
	if (ganadorJugador(tablero, MAQUINA)) return 1000;
	if (ganadorJugador(tablero, HUMANO)) return -1000;
	if (tableroLleno(tablero)) return 0;

	int posibilidadesMaquina = contarPosibilidades(tablero, MAQUINA, HUMANO);
	int posibilidadesHumano = contarPosibilidades(tablero, HUMANO, MAQUINA);

	return posibilidadesMaquina - posibilidadesHumano;
}

char siguienteTurno(char turno) {
	if (turno == MAQUINA) return HUMANO;
	return MAQUINA;
}


void construirArbol(Nodo* nodo, int profundidadMaxima) {
	// se llego al limite
	if (nodo->nivel >= profundidadMaxima) {
		nodo->esHoja = true;
		nodo->valorMinimax = evaluarTablero(nodo->tablero);
		return;
	}

	// el juego ya termino
	if (ganadorJugador(nodo->tablero, HUMANO) ||
		ganadorJugador(nodo->tablero, MAQUINA) ||
		tableroLleno(nodo->tablero)) {
		nodo->esHoja = true;
		nodo->valorMinimax = evaluarTablero(nodo->tablero);
		return;
	}

	vector<Jugada> jugadas = getJugadasValidas(nodo->tablero);

	if (jugadas.empty()) {
		nodo->esHoja = true;
		nodo->valorMinimax = evaluarTablero(nodo->tablero);
		return;
	}

	for (int i = 0; i < (int)jugadas.size(); i++) {
		Jugada j = jugadas[i];

		char nuevoTablero[N][N];
		copiarTablero(nodo->tablero, nuevoTablero);

		nuevoTablero[j.fila][j.col] = nodo->jugador;

		Nodo* hijo = new Nodo(
			nuevoTablero,
			siguienteTurno(nodo->jugador),
			nodo->nivel + 1,
			j
		);

		nodo->hijos.push_back(hijo);

		construirArbol(hijo, profundidadMaxima);
	}
}

int minimax(Nodo* nodo, bool esMaximizador) {
	if (nodo->esHoja) {
		return nodo->valorMinimax;
	}

	if (esMaximizador) {
		int mejor = -10000;

		for (int i = 0; i < (int)nodo->hijos.size(); i++) {
			int valorHijo = minimax(nodo->hijos[i], false);
			if (valorHijo > mejor) {
				mejor = valorHijo;
			}
		}

		nodo->valorMinimax = mejor;
		return mejor;
	}
	else {
		int mejor = 10000;

		for (int i = 0; i < (int)nodo->hijos.size(); i++) {
			int valorHijo = minimax(nodo->hijos[i], true);
			if (valorHijo < mejor) {
				mejor = valorHijo;
			}
		}

		nodo->valorMinimax = mejor;
		return mejor;
	}
}

Jugada mejorMovimiento(char tableroActual[N][N], int profundidadMaxima) {
	Nodo* raiz = new Nodo(tableroActual, MAQUINA, 0, Jugada(-1, -1));

	construirArbol(raiz, profundidadMaxima);
	minimax(raiz, true);
	int mejorValor = -10000;
	Jugada mejor(-1, -1);

	for (int i = 0; i < (int)raiz->hijos.size(); i++) {
		if (raiz->hijos[i]->valorMinimax > mejorValor) {
			mejorValor = raiz->hijos[i]->valorMinimax;
			mejor = raiz->hijos[i]->jugadaQueTrajo;
		}
	}

	delete raiz;
	return mejor;
}


void pedirDatos(int& fila, int& col) {
	do {
		cout << "Ingrese fila: ";
		cin >> fila;
		cout << "Ingrese columna: ";
		cin >> col;

		if (fila < 0 || fila >= N || col < 0 || col >= N) {
			cout << "Entrada no valida.\n";
		}

	} while (fila < 0 || fila >= N || col < 0 || col >= N);
}

int main() {
	char tablero[N][N];
	iniciarTablero(tablero);

	int PROF;
	cout << "Tablero: " << N << "x" << N << endl;
	cout << "Ingrese profundidad del arbol: ";
	cin >> PROF;


	char turno = HUMANO;

	while (true) {
		mostrarTablero(tablero);

		if (turno == HUMANO) {
			int fila, col;
			pedirDatos(fila, col);

			if (!jugar(tablero, fila, col, HUMANO)) {
				cout << "casilla ocupada" << endl;
				continue;
			}

		}
		else {
			cout << "turno de la maquina" << endl;
			Jugada mejor = mejorMovimiento(tablero, PROF);

			if (mejor.fila == -1 || mejor.col == -1) {
				cout << "no se encontro movimiento" << endl;
				break;
			}

			jugar(tablero, mejor.fila, mejor.col, MAQUINA);
		}

		if (ganadorJugador(tablero, turno)) {
			mostrarTablero(tablero);

			if (turno == HUMANO) {
				cout << "Ha ganado el humano" << endl;
			}
			else {
				cout << "Ha ganado la maquina" << endl;
			}
			break;
		}

		if (empate(tablero)) {
			mostrarTablero(tablero);
			cout << "Empate" << endl;
			break;
		}

		turno = siguienteTurno(turno);
	}

	return 0;
}
