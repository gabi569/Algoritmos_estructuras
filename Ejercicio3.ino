using System;

class program
{
    static void Main()
    {
        int[,] matriz =
        {
            {2, 3, 4},
            {3, 4, 5},
            {5, 5, 9}
        };

        int resultado = sumaMatriz(matriz);
        Console.WriteLine($"la suma total de todos los elementos de la matriz es: {resultado}");
    }

    static int sumaMatriz(int[,] matriz)
    {
        int suma = 0;

        for(int i = 0; i < matriz.GetLength(0); i++)
        {
            for (int j = 0; j < matriz.GetLength(1); j++)
            {
                suma += matriz[i, j];
            }
        }

        return suma;
    }
}
