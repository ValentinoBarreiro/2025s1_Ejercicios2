#include "DiccionarioInt.h"

#ifdef DICCIONARIO_INT_IMP

//Si necestita otra estructura se puede definir aqui

int funcHash(int i, int l) { // no me deja usar el nombre hash
	if (i < 0) i = -i;
	return i % l;
}

struct nodoHash {
	int dato;
	nodoHash* sig;
};

struct _representacionDiccionarioInt {
	int cant;
	int largo;
	nodoHash** cuadro;
};

// suponemos que no se puede añador repetidos

DiccionarioInt crearDiccionarioInt(unsigned int esperados) {
	DiccionarioInt d = new _representacionDiccionarioInt;
	d->cant = 0;
	d->cuadro = new nodoHash * [esperados];
	for (int i = 0; i < esperados; i++) {
		d->cuadro[i] = NULL;
	}
	d->largo = esperados;
	return d;
}

void agregar(DiccionarioInt& d, int e) {
	if (!pertenece(d, e)) {
		int id = funcHash(e, d->largo);
		nodoHash* nodo = new nodoHash;
		nodo->dato = e;
		nodo->sig = d->cuadro[id];
		d->cuadro[id] = nodo;
		d->cant++;
	}
}

void borrar(DiccionarioInt& d, int e) {
	int id = funcHash(e, d->largo);
	nodoHash* actual = d->cuadro[id];
	nodoHash* anterior = NULL;

	while (actual != NULL) {
		if (actual->dato == e) {
			if (anterior == NULL) {
				d->cuadro[id] = actual->sig;
			}
			else {
				anterior->sig = actual->sig;
			}
			delete actual;
			d->cant--;
			return;
		}
		anterior = actual;
		actual = actual->sig;
	}
}

bool pertenece(DiccionarioInt d, int e) {
	int id = funcHash(e, d->largo);
	nodoHash* ptr = d->cuadro[id];
	while (ptr != NULL) {
		if (ptr->dato == e) return true;
		ptr = ptr->sig;
	}
	return false;
}

int elemento(DiccionarioInt d) {
	assert(!esVacio(d));
	for (int i = 0; i < d->largo; i++) {
		if (d->cuadro[i] != NULL) {
			return d->cuadro[i]->dato;
		}
	}
}

bool esVacio(DiccionarioInt d) {
	return (d->cant == 0);
}

unsigned int cantidadElementos(DiccionarioInt d) {
	return d->cant;
}

//Pre: recibe una lista de nodoHash
//Post: retorna un clon de la misma sin compartir memoria
nodoHash* clonAux(nodoHash* n) {
	if (n == NULL) return NULL;
	else {
		nodoHash* clon = new nodoHash;
		clon->dato = n->dato;
		clon->sig = NULL;
		nodoHash* ptrClon = clon;
		nodoHash* ptrN = n->sig;
		
		while (ptrN != NULL) {
			nodoHash* nuevo = new nodoHash;
			nuevo->dato = ptrN->dato;
			nuevo->sig = NULL;

			ptrClon->sig = nuevo;
			ptrClon = ptrClon->sig;
			ptrN = ptrN->sig;
		}
		return clon;
	}
}

DiccionarioInt clon(DiccionarioInt d) {
	DiccionarioInt t = new _representacionDiccionarioInt;
	t->cant = d->cant;
	t->largo = d->largo;
	t->cuadro = new nodoHash * [t->largo];
	for (int i = 0; i < t->largo; i++) {
		t->cuadro[i] = clonAux(d->cuadro[i]);
	}
	return t;
}

void destruir(DiccionarioInt& d) {
	for (int i = 0; i < d->largo; i++) {
		nodoHash* ptr = d->cuadro[i];

		while (ptr != NULL) { // borrar c/u de la lista
			nodoHash* a = ptr;
			ptr = ptr->sig;
			delete a;
		}
	}
	delete[] d->cuadro;
	delete d;
	d = NULL;
}

#endif