#include "ColaPrioridadInt.h"

#ifdef COLAPRIORIDAD_INT_IMP

//Si necestita otra estructura se puede definir aqui
struct NodoCola {
	int dato;
	int prior;
	NodoCola* sig;
};
struct _representacionColaPrioridadInt {
	NodoCola* cola;
	int cant;
	int cota;
};

ColaPrioridadInt crearColaPrioridadInt(unsigned int cota) {
	ColaPrioridadInt t = new _representacionColaPrioridadInt;
	t->cant = 0;
	t->cota = cota;
	t->cola = NULL;
	return t;
}

void encolar(ColaPrioridadInt& c, int e, int p) {
	assert(!esLlena(c));

	NodoCola* a = NULL;
	NodoCola* b = c->cola;

	while (b != NULL && b->prior >= p) {
		a = b;
		b = b->sig;
	}

	NodoCola* nuevo = new NodoCola;
	nuevo->dato = e;
	nuevo->prior = p;
	nuevo->sig = NULL;

	if (a == NULL) { // ppio
		nuevo->sig = b;
		c->cola = nuevo;
	}
	else {// en el medio o final
		a->sig = nuevo;
		nuevo->sig = b;
	}
	c->cant++;
}


int principio(ColaPrioridadInt c) {
	assert(!esVacia(c));
	return c->cola->dato;
}

int principioPrioridad(ColaPrioridadInt c) {
	assert(!esVacia(c));
	return c->cola->prior;
}

void desencolar(ColaPrioridadInt& c) {
	assert(!esVacia(c));

	NodoCola* aux = c->cola;
	c->cola = c->cola->sig;
	delete aux;
	aux = NULL;
	c->cant--;
}

bool esVacia(ColaPrioridadInt c) {
	return c->cant == 0;
}

bool esLlena(ColaPrioridadInt c) {
	return c->cant == c->cota;
}

unsigned int cantidadElementos(ColaPrioridadInt c) {
	return c->cant;
}

ColaPrioridadInt clon(ColaPrioridadInt c) {
	ColaPrioridadInt copia = crearColaPrioridadInt(c->cota);

	NodoCola* ptr = c->cola;
	while (ptr != NULL) {
		encolar(copia, ptr->dato, ptr->prior);
		ptr = ptr->sig;
	}
	return copia;
}

void destruir(ColaPrioridadInt& c) {
	while (c->cant != 0) {
		desencolar(c);
	}
	delete c;
	c = NULL;
}

#endif