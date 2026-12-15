using System;

public class ColaCircularInversa<T>
{
    private readonly T[] _datos;
    private readonly int _capacidad;
    private int _frente;   // Dónde se inserta el próximo elemento (avanza en reversa)
    private int _fin;      // Dónde está el elemento más antiguo a extraer (avanza en reversa)
    private int _cantidad;

    public ColaCircularInversa(int capacidad)
    {
        if (capacidad <= 0)
            throw new ArgumentOutOfRangeException(nameof(capacidad), "La capacidad debe ser mayor que 0.");

        _capacidad = capacidad;
        _datos = new T[capacidad];
        _frente = 0;
        _fin = 0;
        _cantidad = 0;
    }

    public bool EstaVacia => _cantidad == 0;
    public bool EstaLlena => _cantidad == _capacidad;
    public int Cantidad => _cantidad;

    private int Retroceder(int indice) => (indice - 1 + _capacidad) % _capacidad;

    public void Encolar(T item)
    {
        if (EstaLlena)
            throw new InvalidOperationException("La cola circular está llena.");

        _datos[_frente] = item;
        _frente = Retroceder(_frente);
        _cantidad++;
    }

    public T Desencolar()
    {
        if (EstaVacia)
            throw new InvalidOperationException("La cola circular está vacía.");

        T valor = _datos[_fin];
        _datos[_fin] = default!;
        _fin = Retroceder(_fin);
        _cantidad--;
        return valor;
    }

    public T VerPrimero()
    {
        if (EstaVacia)
            throw new InvalidOperationException("La cola circular está vacía.");
        return _datos[_fin];
    }
}
