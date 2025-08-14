#include "TablaIntString.h"

#ifdef TABLA_INT_STRING_IMP

//Si necestita otra estructura se puede definir aqui

int funcHashh(int i, int l) {
	if (i < 0) i = -i;
	return i % l;
}

struct nodoHash {
	const char* dato;
	int key;
	nodoHash* sig;
};

struct _representacionTablaIntString {
	int cant;
	int largo;
	nodoHash** tabla;
};

// Pre: s no vacio y apunta a un string 
// Post: devuelve un puntero p copia de s
char* copiarString(const char* s) {
	int l = 0;
	while (s[l] != '\0') l++;
	char* res = new char[l + 1];
	for (int i = 0; i <= l; i++) res[i] = s[i];
	return res;
}

TablaIntString crearTablaIntString(unsigned int esperados) {
	TablaIntString t = new _representacionTablaIntString;
	t->cant = 0;
	t->tabla = new nodoHash * [esperados];
	for (int i = 0; i < esperados; i++) {
		t->tabla[i] = NULL;
	}
	t->largo = esperados;
	return t;
}

void agregar(TablaIntString& t, int d, const char* r) {
	int id = funcHashh(d, t->largo);

	nodoHash* ptr = t->tabla[id];
	while (ptr != NULL) { // chequeo si esta y lo cambio
		if (ptr->key == d) {
			delete[] ptr->dato;
			ptr->dato = copiarString(r);
			return;
		}
		ptr = ptr->sig;
	}// si no esta lo agrego al ppio
	nodoHash* nuevo = new nodoHash;
	nuevo->dato = copiarString(r);
	nuevo->key = d;
	nuevo->sig = t->tabla[id];
	t->tabla[id] = nuevo;
	t->cant++;
}

bool estaDefinida(TablaIntString t, int d) {
	int id = funcHashh(d, t->largo);

	nodoHash* ptr = t->tabla[id];
	while (ptr != NULL) { 
		if (ptr->key == d) {
			return true;
		}
		ptr = ptr->sig;
	}
	return false;
}

const char* recuperar(TablaIntString t, int d) {
	assert(estaDefinida(t, d));
	int id = funcHashh(d, t->largo);

	nodoHash* ptr = t->tabla[id];
	while (ptr != NULL) {
		if (ptr->key == d) {
			return ptr->dato;
		}
		ptr = ptr->sig;
	}
}

void borrar(TablaIntString& t, int d) {
	int id = funcHashh(d, t->largo);

	nodoHash* actual = t->tabla[id];

	if (actual!=NULL && actual->key == d) { // esta al ppio
		t->tabla[id] = actual->sig;
		delete[] actual->dato;
		delete actual;
		t->cant--;
	}
	else {
		nodoHash* anterior = actual;
		actual = actual->sig;

		while (actual != NULL) {
			if (actual->key == d) {
				anterior->sig = actual->sig;
				delete[] actual->dato;
				delete actual;
				actual = anterior->sig;
				t->cant--;
				return;
			}
			else
			{
				anterior = actual;
				actual = actual->sig;
			}
		}
	}
}

int elemento(TablaIntString t) {
	assert(!esVacia(t));
	for (int i = 0; i < t->largo; i++) {
		if (t->tabla[i] != NULL) {
			return t->tabla[i]->key;
		}
	}
}

bool esVacia(TablaIntString t) {
	return t->cant == 0;
}

unsigned int cantidadElementos(TablaIntString t) {
	return t->cant;
}

//Pre: recibe una lista de nodoHash
//Post: borra la lista
void borrarListaNH(nodoHash*& t) {
	while (t != NULL) {
		nodoHash* a = t;
		t = t->sig;
		delete[] a->dato;
		delete a;
	}
	t = NULL;
}
void destruir(TablaIntString& t) {
	for (int i = 0; i < t->largo; i++) {
		if (t->tabla[i] != NULL) {
			borrarListaNH(t->tabla[i]);
		}
	}
	delete[] t->tabla;
	delete t;
	t = NULL;
}

TablaIntString clon(TablaIntString t) {
	TablaIntString clon = new _representacionTablaIntString;
	clon->cant = t->cant;
	clon->largo = t->largo;
	clon->tabla = new nodoHash * [clon->largo];

	for (int i = 0; i < clon->largo; i++) {
		if (t->tabla[i] != NULL) {
			
			nodoHash* nuevo = new nodoHash;
			nuevo->dato = copiarString(t->tabla[i]->dato);
			nuevo->key = t->tabla[i]->key;
			nuevo->sig = NULL;
			clon->tabla[i] = nuevo;

			nodoHash* ptrT = t->tabla[i]->sig;
			nodoHash* ptrC = clon->tabla[i];

			while (ptrT != NULL) {
				nodoHash* nuevo = new nodoHash;
				nuevo->dato = copiarString(ptrT->dato);
				nuevo->key = ptrT->key;
				nuevo->sig = NULL;
				
				ptrC->sig = nuevo;
				ptrC = ptrC->sig;
				ptrT = ptrT->sig;
			}
			
		}
		else clon->tabla[i] = NULL;			
	}
	return clon;
}

#endif