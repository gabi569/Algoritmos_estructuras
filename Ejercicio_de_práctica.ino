using System;

class MedianaApp
{
    static int QuickSelect(int[] arr, int izq, int der, int k)
    {
        while (izq <= der)
        {
            int pivote = arr[der];
            int idxMenor = izq;

            for (int i = izq; i < der; i++)
            {
                if (arr[i] <= pivote)
                {
                    (arr[idxMenor], arr[i]) = (arr[i], arr[idxMenor]);
                    idxMenor++;
                }
            }
            (arr[idxMenor], arr[der]) = (arr[der], arr[idxMenor]);

            if (idxMenor == k)
                return arr[idxMenor];
            else if (idxMenor < k)
                izq = idxMenor + 1;
            else
                der = idxMenor - 1;
        }
        return -1;
    }

    static int MedianaImpar(int[] arr)
    {
        if (arr.Length % 2 == 0)
            throw new ArgumentException("El arreglo debe tener tamaño impar.");

        int[] copia = (int[])arr.Clone();
        int medio = copia.Length / 2;
        return QuickSelect(copia, 0, copia.Length - 1, medio);
    }
}
