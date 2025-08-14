#include "MultisetInt.h"

#ifdef MULTISET_INT_IMP

//Si necestita otra estructura se puede definir aqui

struct NodoCadena {
	int dato;
	NodoCadena* sig;
	int rep; // repeticiones
};
struct _representacionMultisetInt {
	NodoCadena* cadena;
	int cant;
};
// dos multisets son distintos si tienen misma cant de elementos pero un cant mayor
//chequear si en union van los repetidos

MultisetInt crearMultisetInt() {
	MultisetInt m = new _representacionMultisetInt;
	m->cadena = NULL;
	m->cant = 0;
	return m;
}

void agregar(MultisetInt& s, int e, unsigned int ocurrencias){
	if (s->cadena == NULL || e < s->cadena->dato) {
		NodoCadena* nuevo = new NodoCadena;
		nuevo->dato = e;
		nuevo->rep = ocurrencias;
		nuevo->sig = s->cadena;
		s->cadena = nuevo;
		s->cant += ocurrencias;
	}
	else{
		NodoCadena* ptr = s->cadena;
		while (ptr != NULL) {
			if (ptr->dato == e) {
				ptr->rep += ocurrencias;
				s->cant += ocurrencias;
				return;
			}
			if (ptr->sig != NULL && ptr->sig->dato == e) {
				ptr->sig->rep += ocurrencias;
				s->cant += ocurrencias;
				return;
			}
			if (ptr->sig == NULL || ptr->sig->dato > e) {
				NodoCadena* nuevo = new NodoCadena;
				nuevo->dato = e;
				nuevo->rep = ocurrencias;
				nuevo->sig = ptr->sig;
				ptr->sig = nuevo;
				s->cant += ocurrencias;
				return;
			}
			ptr = ptr->sig;
		}
	}
}

void borrar(MultisetInt& s, int e) {
	if (!esVacio(s)) {
		NodoCadena* ptr = s->cadena;
		if (ptr->dato == e) {// primer caso
			if (ptr->rep == 1) {
				s->cadena = ptr->sig;
				delete ptr;
				ptr = NULL;
			}
			else ptr->rep--;
			s->cant--;
		}

		else { 
			while (ptr->sig != NULL) {
				if (ptr->sig->dato == e) {
					if (ptr->sig->rep == 1) { // lo borro
						NodoCadena* a = ptr->sig;
						ptr->sig = ptr->sig->sig;
						delete a;
						a = NULL;
					}
					else ptr->sig->rep--; 
					s->cant--;
					return;
				}
				ptr = ptr->sig;
			}
		}
	}
}

bool pertenece(MultisetInt s, int e) {
	NodoCadena* ptr = s->cadena;
	while (ptr != NULL) {
		if (ptr->dato == e) {
			return true;
		}
		ptr = ptr->sig;
	}
	return false;
}
//Pre: recibe dos NodoCadena
//Post: retonra el de mas reps
NodoCadena* mayor(NodoCadena* a, NodoCadena* b) {
	if (a->rep > b->rep) return a;
	else return b;
}

MultisetInt unionConjuntos(MultisetInt s1, MultisetInt s2) {
	MultisetInt uni = crearMultisetInt();
	NodoCadena* ptr1 = s1->cadena;
	NodoCadena* ptr2 = s2->cadena;

	while (ptr1 != NULL && ptr2 != NULL) {
		if (ptr1->dato == ptr2->dato) {
			agregar(uni, mayor(ptr1,ptr2)->dato, mayor(ptr1, ptr2)->rep);
			ptr1 = ptr1->sig;
			ptr2 = ptr2->sig;
		}
		else if (ptr1->dato < ptr2->dato) {
			agregar(uni, ptr1->dato, ptr1->rep);
			ptr1 = ptr1->sig;
		}
		else {
			agregar(uni, ptr2->dato, ptr2->rep);
			ptr2 = ptr2->sig;
		}
	}
	while (ptr1 != NULL) {
		agregar(uni, ptr1->dato, ptr1->rep);
		ptr1 = ptr1->sig;
	}
	while (ptr2 != NULL) {
		agregar(uni, ptr2->dato, ptr2->rep);
		ptr2 = ptr2->sig;
	}
	return uni;
}

//Pre: recibe dos NodoCadena con mismo dato
//Post: retonra el de menor reps
NodoCadena* menor(NodoCadena* a, NodoCadena* b) {
	if (a->rep < b->rep) return a;
	else return b;
}

MultisetInt interseccionConjuntos(MultisetInt s1, MultisetInt s2) {
	MultisetInt inter = crearMultisetInt();
	NodoCadena* ptr1 = s1->cadena;
	NodoCadena* ptr2 = s2->cadena;
	while (ptr1 != NULL && ptr2 != NULL) {
		if (ptr1->dato == ptr2->dato) {
			agregar(inter, ptr1->dato, menor(ptr1, ptr2)->rep);
			ptr1 = ptr1->sig;
			ptr2 = ptr2->sig;
		}
		else {
			if (ptr1->dato > ptr2->dato) {
				ptr2 = ptr2->sig;
			}
			else ptr1 = ptr1->sig;
		}
	}
	return inter;
}

MultisetInt diferenciaConjuntos(MultisetInt s1, MultisetInt s2) {
	MultisetInt dif = crearMultisetInt();
	NodoCadena* ptr1 = s1->cadena;
	NodoCadena* ptr2 = s2->cadena;

	while (ptr1 != NULL) {
		// Si ptr2 terminó, agregar todo lo que queda en ptr1
		if (ptr2 == NULL || ptr1->dato < ptr2->dato) {
			agregar(dif, ptr1->dato, ptr1->rep);
			ptr1 = ptr1->sig;
		}
		else if (ptr1->dato > ptr2->dato) {
			ptr2 = ptr2->sig;
		}
		else { // ptr1->dato == ptr2->dato
			if (ptr1->rep > ptr2->rep)
				agregar(dif, ptr1->dato, ptr1->rep - ptr2->rep);
			ptr1 = ptr1->sig;
			ptr2 = ptr2->sig;
		}
	}
	return dif;
}

bool contenidoEn(MultisetInt s1, MultisetInt s2) {
	NodoCadena* ptr1 = s1->cadena;
	NodoCadena* ptr2 = s2->cadena;

	while (ptr1 != NULL) {
		if (ptr2 == NULL) return false;
		if (ptr1->dato == ptr2->dato && ptr1->rep <= ptr2->rep) {
			ptr1 = ptr1->sig;
			ptr2 = ptr2->sig;
		}
		else {
			if (ptr1->dato > ptr2->dato) ptr2 = ptr2->sig;
			else return false;
		}
	}
	return true;
}

int elemento(MultisetInt s) {
	assert(!esVacio(s));
	return s->cadena->dato;
}

bool esVacio(MultisetInt s) {
	return s->cant == 0;
}

unsigned int cantidadElementos(MultisetInt s) {
	return s->cant;
}

void destruir(MultisetInt& s) {
	while (s->cadena != NULL) {
		NodoCadena* aux = s->cadena;
		s->cadena = s->cadena->sig;
		delete aux;
		aux = NULL;		
	}
	delete s;
	s = NULL;
}

//pre: recibe una nodocadena
//post: lo copia
NodoCadena* copiarNC(NodoCadena* n) {
	if (n == NULL) return NULL;
	NodoCadena* copi = new NodoCadena;
	copi->dato = n->dato;
	copi->rep = n->rep;
	copi->sig = copiarNC(n->sig);
	return copi;
}

MultisetInt clon(MultisetInt s) {
	MultisetInt copia = crearMultisetInt();
	copia->cant = s->cant;
	copia->cadena = copiarNC(s->cadena);
	return copia;
}

#endif