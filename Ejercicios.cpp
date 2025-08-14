#include "Ejercicios.h"


//Pre: recibe un lista vacia y un arbol
//Post: agrega recursivamente los valores del arbol en la lista
void EnlistarAux(ListaOrdInt& l, NodoABInt* a) {
	if (a != NULL) {
		EnlistarAux(l, a->izq);
		agregar(l,a->dato);
		EnlistarAux(l, a->der);	
	}
}
	
ListaOrdInt Enlistar(NodoABInt* a){
	ListaOrdInt l = crearListaOrdInt();
	EnlistarAux(l, a);	
	return l;
}

ListaOrdInt UnionListaOrd(ListaOrdInt l1, ListaOrdInt l2){
	ListaOrdInt l = crearListaOrdInt();
	ListaOrdInt copia1 = clon(l1);
	ListaOrdInt copia2 = clon(l2);

	while (!esVacia(copia1) && !esVacia(copia2)) {
		int m1 = minimo(copia1);
		int m2 = minimo(copia2);
		if (m1 < m2) {
			agregar(l, m1);
			borrarMinimo(copia1);
		}
		else {
			agregar(l, m2);
			borrarMinimo(copia2);
		}
	}

	while (!esVacia(copia1)) {
		int n = minimo(copia1);
		agregar(l,n);
		borrarMinimo(copia1);
	}
	while (!esVacia(copia2)) {
		int n = minimo(copia2);
		agregar(l, n);
		borrarMinimo(copia2);
	}
	return l;
}

bool EstaContenida(PilaInt p1, PilaInt p2){
	PilaInt copi1 = clon(p1);
	PilaInt copi2 = clon(p2);
	PilaInt restaurarC2 = clon(copi2);
	bool flag = true;

	while (!esVacia(copi1) && flag) {
		int a = top(copi1);
		pop(copi1);
		bool esta = false;
		PilaInt aux = crearPilaInt();

		while (!esVacia(copi2)) {
			int b = top(copi2);
			pop(copi2);
			if (!esta && a == b) {
				esta = true; // lo encontramos, no lo guardamos
			}
			else {
				push(aux, b);
			}
		}

		// Restaurar copi2 desde aux
		while (!esVacia(aux)) {
			push(copi2, top(aux));
			pop(aux);
		}

		if (!esta) {
			flag = false;
		}
	}
	return flag;
}

ListaOrdInt ObtenerRepetidos(MultisetInt m) {
	MultisetInt copia = clon(m);
	ListaOrdInt repetido = crearListaOrdInt();
	
	while (!esVacio(copia)) {
		int a = elemento(copia);
		int check = 2;
		while (!esVacio(copia) && elemento(copia) == a) {
			borrar(copia, a);
			check--;
		}
		if (check <= 0) { // borro el elemento por lo menos dos veces (osea q esta repetido
			agregar(repetido, a);
		}
	}
	destruir(copia);
	return repetido;
}

MultisetInt Xor(MultisetInt m1, MultisetInt m2){
	return unionConjuntos(diferenciaConjuntos(m1,m2),diferenciaConjuntos(m2,m1));
}

ColaPrioridadInt MenorPrioridad(ColaPrioridadInt c) {
	ColaPrioridadInt copia = clon(c);

	int p = 0;
	int cota = 0;
	while (!esVacia(copia)) { // hallar el menor p
		if (p == principioPrioridad(copia)) {
			cota++;
		}
		else {
			cota = 1;
			p = principioPrioridad(copia);
		}
		desencolar(copia);
	}
	destruir(copia);
	copia = clon(c);
	ColaPrioridadInt rtn = crearColaPrioridadInt(cota);

	while (!esVacia(copia)) { // encolar los que tengan el menor p
		if (principioPrioridad(copia) == p) {
			encolar(rtn, principio(copia), p);
	
		}
		desencolar(copia);
	}
	destruir(copia);
	return rtn;
}

