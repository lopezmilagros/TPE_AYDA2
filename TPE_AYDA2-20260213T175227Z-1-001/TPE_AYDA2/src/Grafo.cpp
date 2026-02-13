#include "Grafo.h"
#include "Rutas.h"

#include <iostream>
#include <fstream>

/*
 * Arco
 */

template <typename C>
Grafo<C>::Arco::Arco()
{

}

template <typename C>
Grafo<C>::Arco::Arco(int adyacente, const C & costo)
{
    vertice= adyacente;
    this->costo= costo;
}

template <typename C>
int Grafo<C>::Arco::devolver_adyacente() const
{
    return vertice;
}

template <typename C>
const C & Grafo<C>::Arco::devolver_costo() const
{
      return costo;
}

/*
 * Grafo
 */

template <typename C>
Grafo<C>::Grafo()
{

}

template <typename C>
Grafo<C>::Grafo(const Grafo<C> & otroGrafo)
{
    grafo= otroGrafo.grafo;
}

template <typename C>
Grafo<C>::~Grafo()
{
    vaciar();
}

template <typename C>
Grafo<C> & Grafo<C>::operator = (const Grafo & otroGrafo)
{
    this->grafo= otroGrafo.grafo;
    return *this;
}

template <typename C>
bool Grafo<C>::esta_vacio() const
{
    return grafo.empty();
}

template <typename C>
int Grafo<C>::devolver_longitud() const
{
    return grafo.size();
}

template <typename C>
bool Grafo<C>::existe_vertice(int vertice) const
{
    if (grafo.count(vertice))
        return true;
    else
        return false;
}

template <typename C>
bool Grafo<C>::existe_arco(int origen, int destino) const
{
    if (grafo.count(origen))
    {
        map <int, Arco> grafo_aux;
        grafo_aux= grafo.at(origen);// Accede al mapa interno
        if (grafo_aux.count(destino))
            return true;
    }
    return false; // Si no se encuentra el arco, devuelve false
}

template <typename C>
const C& Grafo<C>::costo_arco(int origen, int destino) const
{
    assert(existe_arco(origen, destino) == true);
    typename map< int, Arco> :: const_iterator it1 = grafo.at(origen).find(destino);
    return(it1->second.devolver_costo());
}

template <typename C>
void Grafo<C>::devolver_vertices(list<int> & vertices) const
{
    if(! grafo.empty()){
        vertices.clear();
        typename std::map<int, std::map <int, Arco>>:: const_iterator it= grafo.begin();
        for (it; it != grafo.end(); it++)
            vertices.push_back(it->first);
    }

}

template <typename C>
void Grafo<C>::devolver_adyacentes(int origen, list<Arco> & adyacentes) const
{
    if (grafo.count(origen))
    {
        adyacentes.clear();
        map <int, Arco> aux_adyacentes = grafo.at(origen);
        if (!aux_adyacentes.empty()) {
            typename map<int, Arco>:: iterator it= aux_adyacentes.begin();
            for (it; it != aux_adyacentes.end(); it++)
            {
               Arco auxiliar_arc = it->second;
               Arco arconuevo(it->first, auxiliar_arc.devolver_costo());
               adyacentes.push_back(arconuevo);
            }
        }
    }
}

template <typename C>
void Grafo<C>::agregar_vertice(int vertice)
{
    if (!(grafo.count(vertice)))
    {
        grafo[vertice];
    }
}

template <typename C>
void Grafo<C>::eliminar_vertice(int vertice)
{
    if (grafo.count(vertice))
    {
        map <int, Arco> aux_eliminador = grafo[vertice]; //conseguimos todos los adyacentes a "vertice"
        typename map <int, Arco>::iterator it=aux_eliminador.begin();
        map <int, Arco> aux2;
        for (it; it != aux_eliminador.end(); it++) //recorre todos los adyacentes a "vertice"
        {
            int conex= it->first;
            aux2= grafo.at(conex); // por cada adyacente
            aux2.erase(vertice); // borra "vertice" del mapa interno
            grafo[conex]= aux2; // remplaza por el mapa sin "vertice"
        }
           grafo.erase(vertice); //finalmente borra "vertice"
    }
}

template <typename C>
void Grafo<C>::modificar_costo_arco(int origen, int destino, const C & costo)
{
    if (grafo.count(origen))
    {
        map <int, Arco> aux_destino = grafo[origen];
        if (aux_destino.count(destino))
        {
            Arco aux_arco(origen, costo);
            aux_destino[destino] = aux_arco;
            grafo[origen]= aux_destino;
        }
    }
}

template <typename C>
void Grafo<C>::agregar_arco(int origen, int destino, const C & costo)
{
    if ((grafo.count(origen)) && grafo.count(destino))
    {
        map <int, Arco> aux_mapa= grafo[origen];
        if (!aux_mapa.count(destino))
        {
            Arco arco_aux(origen, costo);
            aux_mapa[destino] = arco_aux;
            grafo[origen] = aux_mapa;
        }
    }
}

template <typename C>
void Grafo<C>::eliminar_arco(int origen, int destino)
{
    if ((grafo.count(origen)) && (grafo.count(destino)))
    {
        map <int, Arco> mapa_origen = grafo[origen];
        map <int, Arco> mapa_destino = grafo[destino];
        if ((mapa_origen.count(destino)) && (mapa_destino.count(origen)))
        {
            mapa_origen.erase(destino);
            mapa_destino.erase(origen);
            grafo[origen] = mapa_origen;
            grafo[destino] = mapa_destino;
        }
    }
}

template <typename C>
void Grafo<C>::vaciar()
{
    grafo.clear();
}


template class Grafo<int>;
using namespace std;
template class Grafo<string>;
template class Grafo<Rutas>;
