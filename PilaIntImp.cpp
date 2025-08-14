#include "PilaInt.h"

#ifdef PILA_INT_IMP

//Si necestita otra estructura se puede definir aqui

struct NodoPila {
	int dato; 
	NodoPila* sig; // el de abajo lol
};

struct _representacionPilaInt {
	NodoPila* cima;
	int cant;
};


PilaInt crearPilaInt() {
	PilaInt p = new _representacionPilaInt;
	p->cima = NULL;
	p->cant = 0;
	return p;
}

void push(PilaInt& p, int e) {
	NodoPila* nuevo = new NodoPila;
	nuevo->dato = e;
	nuevo->sig = p->cima;
	p->cima = nuevo;
	p->cant++;
}

int top(PilaInt p) {
	assert(!esVacia(p));
	return p->cima->dato;
}

void pop(PilaInt& p) {
	if (!esVacia(p)) {
		NodoPila* aux = p->cima;
		p->cima = p->cima->sig;
		delete aux;
		p->cant--;
	}
}

unsigned int cantidadElementos(PilaInt p) {
	return p->cant;
}

bool esVacia(PilaInt p) {
	return (p->cant == 0);
}

PilaInt clon(PilaInt p) {
	if (p->cant == 0) return crearPilaInt();

	PilaInt g = new _representacionPilaInt;
	g->cant = p->cant;
	NodoPila* nodoCima = new NodoPila;
	nodoCima->dato = p->cima->dato;
	nodoCima->sig = NULL;
	g->cima = nodoCima;

	NodoPila* ptrG = nodoCima;
	NodoPila* ptrP = p->cima->sig;
	
	while (ptrP != NULL) {
		NodoPila* nodo = new NodoPila;
		nodo->dato = ptrP->dato;
		nodo->sig = NULL;

		ptrG->sig = nodo;
		ptrG = nodo;
		ptrP = ptrP->sig;
	}
	return g;
}

void destruir(PilaInt& p) {
	while (!esVacia(p)) {
		pop(p);
	}
	delete p;
	p = NULL;
}


#endif