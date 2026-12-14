using System;

class GestionHotel
{
    const int PISOS = 5;
    const int HABITACIONES = 10;

    static void Main()
    {
        double[,] hotel = new double[PISOS, HABITACIONES];
        int opcion;

        do
        {
            Console.WriteLine("\n--- HOTEL DE LUJO (5 PISOS x 10 HABITACIONES) ---");
            Console.WriteLine("1. Registrar huesped");
            Console.WriteLine("2. Ingreso por piso y piso mas rentable");
            Console.WriteLine("3. Porcentaje de ocupacion y habitaciones vacias en un piso");
            Console.WriteLine("4. Detectar pisos vacios para limpieza");
            Console.WriteLine("5. Buscar habitacion ocupada mas cara");
            Console.WriteLine("6. Salir");
            Console.Write("Opcion: ");
            int.TryParse(Console.ReadLine(), out opcion);

            switch (opcion)
            {
                case 1:
                    Console.Write("Piso (0-4): ");
                    int.TryParse(Console.ReadLine(), out int p);
                    Console.Write("Habitacion (0-9): ");
                    int.TryParse(Console.ReadLine(), out int h);
                    Console.Write("Precio de la habitacion: ");
                    double.TryParse(Console.ReadLine(), out double precio);

                    if (p < 0 || p >= PISOS || h < 0 || h >= HABITACIONES)
                        Console.WriteLine("Piso o habitacion fuera de rango.");
                    else if (hotel[p, h] != 0)
                        Console.WriteLine("Error: la habitacion ya se encuentra ocupada.");
                    else if (precio <= 0)
                        Console.WriteLine("El precio debe ser mayor a 0.");
                    else
                    {
                        hotel[p, h] = precio;
                        Console.WriteLine("Huesped registrado con exito.");
                    }
                    break;

                case 2:
                    int mejorPiso = 0;
                    double mayorIngreso = -1;
                    for (int i = 0; i < PISOS; i++)
                    {
                        double ingresoPiso = CalcularIngresoPiso(hotel, i);
                        Console.WriteLine($"Piso {i}: ${ingresoPiso:F2}");
                        if (ingresoPiso > mayorIngreso)
                        {
                            mayorIngreso = ingresoPiso;
                            mejorPiso = i;
                        }
                    }
                    Console.WriteLine("Pisoquegeneramasdinero:PisomejorPiso({mayorIngreso:F2}).");
                    break;

                case 3:
                    int ocupadas = 0;
                    for (int i = 0; i < PISOS; i++)
                        for (int j = 0; j < HABITACIONES; j++)
                            if (hotel[i, j] > 0) ocupadas++;

                    double porcentaje = (ocupadas * 100.0) / (PISOS * HABITACIONES);
                    Console.WriteLine($"Porcentaje de ocupacion total: {porcentaje:F1}% ({ocupadas}/50)");

                    Console.Write("Ingrese piso (0-4) para ver habitaciones vacias: ");
                    if (int.TryParse(Console.ReadLine(), out int pisoConsulta) && pisoConsulta >= 0 && pisoConsulta < PISOS)
                    {
                        Console.Write($"Habitaciones vacias en piso {pisoConsulta}: ");
                        for (int j = 0; j < HABITACIONES; j++)
                            if (hotel[pisoConsulta, j] == 0) Console.Write($"{j} ");
                        Console.WriteLine();
                    }
                    else
                    {
                        Console.WriteLine("Piso invalido.");
                    }
                    break;

                case 4:
                    bool hayVacio = false;
                    for (int i = 0; i < PISOS; i++)
                    {
                        if (CalcularIngresoPiso(hotel, i) == 0)
                        {
                            Console.WriteLine($"Piso {i} esta completamente vacio -> enviar equipo de limpieza.");
                            hayVacio = true;
                        }
                    }
                    if (!hayVacio) Console.WriteLine("No hay pisos completamente vacios.");
                    break;

                case 5:
                    double maxPrecio = 0;
                    int vipPiso = -1, vipHab = -1;
                    for (int i = 0; i < PISOS; i++)
                    {
                        for (int j = 0; j < HABITACIONES; j++)
                        {
                            if (hotel[i, j] > maxPrecio)
                            {
                                maxPrecio = hotel[i, j];
                                vipPiso = i;
                                vipHab = j;
                            }
                        }
                    }
                    if (vipPiso != -1)
                        Console.WriteLine("HabitacionVIPocupadamascara:PisovipPiso,HabvipHab({maxPrecio:F2}).");
                    else
                        Console.WriteLine("No hay habitaciones ocupadas actualmente.");
                    break;
            }
        } while (opcion != 6);
    }

    static double CalcularIngresoPiso(double[,] hotel, int piso)
    {
        double suma = 0;
        for (int j = 0; j < HABITACIONES; j++)
            suma += hotel[piso, j];
        return suma;
    }
}

