using System;

class BusquedaBinariaDemo
{
    static int busquedaB(int[] arreglo, int objetivo)
    {
        int inicio = 0;
        int fin = arreglo.Length - 1;

        while (inicio <= fin)
        {
            int medio = inicio + (fin - inicio) / 2;

            if (arreglo[medio] == objetivo)
                return medio;
            else if (arreglo[medio] < objetivo)
                inicio = medio + 1;
            else
                fin = medio - 1;
        }

        return -1;
    }

    static void Main()
    {
        int[] numeros = { 3, 8, 15, 23, 42, 56, 78, 91 };
        int objetivo = 42;
        int indice = busquedaB(numeros, objetivo);

        if (indice != -1)
            Console.WriteLine($"Elemento {objetivo} encontrado en la posicion {indice}.");
        else
            Console.WriteLine($"Elemento {objetivo} no encontrado en el arreglo.");
    }
}
