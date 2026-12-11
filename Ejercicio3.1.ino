using System;

//El resultado sera 1, porque dice que en la columna 1 esta el elemento máximo.
class program
{
    static void Main()
    {
        int[,] matriz =
        {
            {12, 45, 23},
            {3, 4, 6,},
            {36, 42, 28}
        };

        int columnaMax = MaximaColumna(matriz);
        Console.WriteLine($"la columna que contiene el elemento maximo es: {columnaMax}");
    }

    static int MaximaColumna(int[,] matriz)
    {
        if (matriz == null || matriz.Length == 0);

        int filas = matriz.GetLength(0);
        int columnas = matriz.GetLength(1);

        int maximo = matriz[0, 0];
        int columnaDelMaximo = 0;

        for (int i = 0; i < filas; i++)
        {
            for (int j = 0; j < columnas; j++)
            {
                if (matriz[i,j] > maximo)
                {
                    maximo = matriz[i, j];
                    columnaDelMaximo = j;
                }
            }
        }

        return columnaDelMaximo;
    }
}
