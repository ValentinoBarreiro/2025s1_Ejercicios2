#include "ColaInt.h"

#ifdef COLA_INT_IMP

//Si necestita otra estructura se puede definir aqui

struct NodoCola {
	int dato;
	NodoCola* sig;
};

struct _representacionColaInt {
	NodoCola* primero, * ultimo;
	int cant;
};

ColaInt crearColaInt() {
	ColaInt c = new _representacionColaInt;
	c->cant = 0;
	c->primero = NULL;
	c->ultimo = NULL;
	return c;
}

void encolar(ColaInt& c, int e) {
	NodoCola* nodo = new NodoCola;
	nodo->dato = e;
	nodo->sig = NULL;
	if (esVacia(c)) c->primero = nodo;
	else c->ultimo->sig = nodo;
	c->ultimo = nodo;
	c->cant++;
}

int principio(ColaInt c) {
	assert(!esVacia(c));
	return c->primero->dato;
}

void desencolar(ColaInt& c) {
	assert(!esVacia(c));
	NodoCola* aux = c->primero;
	c->primero = c->primero->sig;
	if (c->primero == NULL) c->ultimo = NULL;
	delete aux;
	c->cant--;
}

bool esVacia(ColaInt c) {
	return (cantidadElementos(c)==0);
}

unsigned int cantidadElementos(ColaInt c) {
	return c->cant;
}

ColaInt clon(ColaInt c) {
	ColaInt clon = crearColaInt();
	NodoCola* ptrC = c->primero;

	while (ptrC!=NULL) {
		encolar(clon, ptrC->dato);
		ptrC = ptrC->sig;
	}
	return clon;
}

void destruir(ColaInt& c) {
	while (c->primero != NULL) {
		NodoCola* aux = c->primero;
		c->primero = c->primero->sig;
		delete aux;
	}
	delete c;
	c = NULL;
}

#endif