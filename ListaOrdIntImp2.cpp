#include "ListaOrdInt.h"

#ifdef LISTA_ORD_INT_IMP_2

struct NodoABB {
	int dato;
	int rep;
	NodoABB* izq;
	NodoABB* der;
};

struct _representacionListaOrdInt {
	NodoABB* abb;
	int cant;
};

ListaOrdInt crearListaOrdInt() {
	ListaOrdInt l = new _representacionListaOrdInt;
	l->abb = NULL;
	l->cant = 0;
	return l;
}

// Pre: recibe un NodoABB y un valor a buscar
// Post: devuelve el Nodo igual a 'e' o el nodo donde deberia estar 'e' (NULL)
NodoABB*& buscarNodo(NodoABB*& a, int e) {
	if (a == NULL || a->dato == e) return a;
	else if (a->dato > e) {
		return buscarNodo(a->izq, e);
	}
	else { //if (a->dato < e) {
		return buscarNodo(a->der, e);
	}
}

void agregar(ListaOrdInt& l, int e) {
	NodoABB*& a = buscarNodo(l->abb, e);
	if (a == NULL) {
		NodoABB* nodo = new NodoABB;
		nodo->dato = e;
		nodo->der = NULL;
		nodo->izq = NULL;
		nodo->rep = 1;
		a = nodo;
	} else { //a == e
		a->rep++;
		
	}
	l->cant++;
}

//Pre: recibe un ABB no vacio
//Post: devuelve el nodo mas chico
NodoABB*& elMenor (NodoABB*& a) {
	if (a->izq == NULL) return a;
	else return elMenor(a->izq);
}

void borrarMinimo(ListaOrdInt& l) {
	if (l->abb == NULL) return;
	NodoABB*& a = elMenor(l->abb);

	if (a->rep > 1) { // repetidosss
		a->rep--;
	}
	else if (a->der == NULL) {
		delete a;
		a = NULL;
	}
	else { // tiene algo a la der
		NodoABB* aux = a;
		a = a->der;
		delete aux;
		aux = NULL;
	}
	l->cant--;
}

//Pre: recibe un ABB no vacio
//Post: devuelve el nodo mas grande
NodoABB*& elMayor(NodoABB*& a) {
	if (a->der == NULL) return a;
	else return elMayor(a->der);
}

void borrarMaximo(ListaOrdInt& l) {
	if (l->abb == NULL) return;
	NodoABB*& a = elMayor(l->abb);

	if (a->rep > 1) { // repetidosss
		a->rep--;
	}
	else if (a->izq == NULL) {
		delete a;
		a = NULL;
	}
	else { // tiene algo a la der
		NodoABB* aux = a;
		a = a->izq;
		delete aux;
		aux = NULL;
	}
	l->cant--;
}

void borrar(ListaOrdInt& l, int e) {
	NodoABB*& a = buscarNodo(l->abb, e);

	if (a != NULL) {
		if (a->rep > 1) a->rep--;
		else if (a->izq == NULL && a->der == NULL) {
			delete a;
			a = NULL;
		}
		else if (a->der == NULL) {
			NodoABB* aux= a;
			a = a->izq;
			delete aux;
		}
		else if (a->izq == NULL) {
			NodoABB* aux = a;
			a = a->der;
			delete aux;
		}
		else { // a.der && a.izq != NULL
			NodoABB* max = elMayor(a->izq);
			a->dato = max->dato;
			a->rep = max->rep;
			borrar(l, max->dato);
			l->cant++;
		}
		l->cant--;
	}
}

int minimo(ListaOrdInt l) {
	assert(!esVacia(l));
	return (elMenor(l->abb))->dato;
}

int maximo(ListaOrdInt l) {
	assert(!esVacia(l));
	return (elMayor(l->abb))->dato;
}

bool existe(ListaOrdInt l, int e) {
	return buscarNodo(l->abb, e) != NULL;
}

bool esVacia(ListaOrdInt l) {
	return (l->cant == 0);
}

unsigned int cantidadElementos(ListaOrdInt l) {
	return l->cant;
}

//PRE recibe un NodoABB a
// post: crea una copia de a sin compartir memoria
NodoABB* clonar(NodoABB* a) {
	if (a == NULL) return NULL;

	NodoABB* clon = new NodoABB;
	clon->dato = a->dato;
	clon->rep = a->rep;
	clon->der = clonar(a->der);
	clon->izq = clonar(a->izq);
	return clon;
}

ListaOrdInt clon(ListaOrdInt l) {
	ListaOrdInt rtn = crearListaOrdInt();
	rtn->abb = clonar(l->abb);
	rtn->cant = l->cant;
	return rtn;
}

//Pre: recibe un NodoABB a
//Post: borra recursivamente el abb a
void destruirAux(NodoABB* a) {
	if (a != nullptr) {
		destruirAux(a->der);
		destruirAux(a->izq);
		delete a;
	}
}

void destruir(ListaOrdInt& l) {
	destruirAux(l->abb);
	delete l;
	l = NULL;
}

#endif