#include "ListaPosInt.h"

#ifdef LISTA_POS_INT_IMP

//Si necestita otra estructura se puede definir aqui

struct _representacionListaPosInt {
	int cant;
	int largo;
	int* vect;
};

ListaPosInt crearListaPosInt(){
	ListaPosInt l = new _representacionListaPosInt;
	l->cant = 0;
	l->largo = 10;
	l->vect = new int[10];
	return l;
}

void agregar(ListaPosInt& l, int e, unsigned int pos){
	if (l->cant == l->largo) { // agregar memoria
		int a = l->largo + 5;
		int* nuevo= new int[a];
		for (int i = 0; i < l->largo; i++) {
			nuevo[i] = l->vect[i];
		}
		delete[] l->vect;
		l->vect = nuevo;
		l->largo = a;
	}

	if (pos >= l->cant) { // agrega al final
		l->vect[l->cant] = e;
	}
	else { // mueve los otros
		int act = e;
		while (pos != l->cant) {
			int prox = l->vect[pos];
			l->vect[pos] = act;
			act = prox;
			pos++;
		}
		l->vect[pos] = act;
	}
	l->cant++;
}

void borrar(ListaPosInt& l, unsigned int pos){
	if (pos < l->cant) {
		for (int i = pos; i < l->cant - 1; ++i) {
			l->vect[i] = l->vect[i + 1];
		}
		l->cant--;
	}
}

int elemento(ListaPosInt l, unsigned int pos){
	assert(pos < cantidadElementos(l));
	return l->vect[pos];
}

bool esVacia(ListaPosInt l){
	return (cantidadElementos(l) == 0);
}

unsigned int cantidadElementos(ListaPosInt l){
	return l->cant;
}

ListaPosInt clon(ListaPosInt l){
	ListaPosInt clon = new _representacionListaPosInt;
	clon->cant = l->cant;
	clon->largo = l->largo;

	int largo = clon->largo;
	int* nuevo = new int[largo];
	for (int i = 0; i < l->cant; i++) {
		nuevo[i] = l->vect[i];
	}
	clon->vect = nuevo;
	return clon;
}

void destruir(ListaPosInt& l){
	delete[] l->vect;
	delete l;
	l = NULL;
}


#endif