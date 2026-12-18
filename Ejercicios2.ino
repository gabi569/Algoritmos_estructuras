using System;
using System.Globalization;

class Ejercicio2HotelMatriz
{
    const int PISOS = 5;
    const int HABITACIONES = 10;

    static void Main()
    {
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;
        double[,] hotel = new double[PISOS, HABITACIONES];

        bool salir = false;
        while (!salir)
        {
            Console.WriteLine("\n=== GESTION HOTEL DE LUJO (5 PISOS x 10 HABITACIONES) ===");
            Console.WriteLine("1. Registrar huesped (ocupar habitacion)");
            Console.WriteLine("2. Analisis de rentabilidad por piso");
            Console.WriteLine("3. Estadisticas de densidad y habitaciones vacias");
            Console.WriteLine("4. Mantenimiento: detectar pisos vacios");
            Console.WriteLine("5. Busqueda VIP: habitacion ocupada mas cara");
            Console.WriteLine("6. Mostrar matriz del hotel");
            Console.WriteLine("7. Salir");
            Console.Write("Seleccione una opcion: ");

            switch (Console.ReadLine()?.Trim())
            {
                case "1":
                    RegistrarHuesped(hotel);
                    break;
                case "2":
                    AnalisisRentabilidad(hotel);
                    break;
                case "3":
                    EstadisticasDensidad(hotel);
                    break;
                case "4":
                    DetectarPisosVacios(hotel);
                    break;
                case "5":
                    BusquedaVip(hotel);
                    break;
                case "6":
                    MostrarMatriz(hotel);
                    break;
                case "7":
                    salir = true;
                    break;
                default:
                    Console.WriteLine("Opcion invalida.");
                    break;
            }
        }
    }

    // Gestion de ocupacion
    static void RegistrarHuesped(double[,] hotel)
    {
        Console.Write($"Ingrese Piso (0-{PISOS - 1}): ");
        if (!int.TryParse(Console.ReadLine(), out int piso) || piso < 0 || piso >= PISOS)
        {
            Console.WriteLine("Piso fuera de rango.");
            return;
        }

        Console.Write($"Ingrese Habitacion (0-{HABITACIONES - 1}): ");
        if (!int.TryParse(Console.ReadLine(), out int hab) || hab < 0 || hab >= HABITACIONES)
        {
            Console.WriteLine("Habitacion fuera de rango.");
            return;
        }

        if (hotel[piso, hab] > 0)
        {
            Console.WriteLine($"La habitacion {hab} del piso {piso} ya esta ocupada (${hotel[piso, hab]:F2}).");
            return;
        }

        Console.Write("Ingrese precio de la habitacion (> 0): ");
        if (!double.TryParse(Console.ReadLine(), out double precio) || precio <= 0)
        {
            Console.WriteLine("Precio invalido.");
            return;
        }

        hotel[piso, hab] = precio;
        Console.WriteLine($"Registro exitoso: Piso {piso}, Habitacion {hab} asignada por ${precio:F2}.");
    }

    // Analisis de rentabilidad
    static void AnalisisRentabilidad(double[,] hotel)
    {
        Console.WriteLine("\n--- Ingreso total por piso ---");
        int mejorPiso = 0;
        double mayorIngreso = -1;

        for (int p = 0; p < PISOS; p++)
        {
            double ingresoPiso = 0;
            for (int h = 0; h < HABITACIONES; h++)
            {
                ingresoPiso += hotel[p, h];
            }

            Console.WriteLine($"Piso {p}: ${ingresoPiso:F2}");
            if (ingresoPiso > mayorIngreso)
            {
                mayorIngreso = ingresoPiso;
                mejorPiso = p;
            }
        }

        Console.WriteLine($"Piso que genera mas dinero: Piso {mejorPiso} (${mayorIngreso:F2})");
    }

    // Estadisticas de densidad
    static void EstadisticasDensidad(double[,] hotel)
    {
        int ocupadas = 0;
        int totalHabitaciones = PISOS * HABITACIONES;

        for (int p = 0; p < PISOS; p++)
        {
            for (int h = 0; h < HABITACIONES; h++)
            {
                if (hotel[p, h] > 0)
                    ocupadas++;
            }
        }

        double porcentajeOcupacion = (ocupadas * 100.0) / totalHabitaciones;
        Console.WriteLine($"\nOcupacion total del hotel: {porcentajeOcupacion:F2}% ({ocupadas}/{totalHabitaciones} habitaciones)");

        Console.Write($"Ingrese un piso (0-{PISOS - 1}) para ver habitaciones vacias: ");
        if (int.TryParse(Console.ReadLine(), out int pisoSolicitado) && pisoSolicitado >= 0 && pisoSolicitado < PISOS)
        {
            Console.Write($"Habitaciones vacias en Piso {pisoSolicitado}: ");
            bool hayVacias = false;
            for (int h = 0; h < HABITACIONES; h++)
            {
                if (hotel[pisoSolicitado, h] == 0)
                {
                    Console.Write($"{h} ");
                    hayVacias = true;
                }
            }
            if (!hayVacias) Console.Write("Ninguna (piso completo)");
            Console.WriteLine();
        }
        else
        {
            Console.WriteLine("Piso invalido.");
        }
    }

    // Mantenimiento: pisos completamente vacios
    static void DetectarPisosVacios(double[,] hotel)
    {
        Console.WriteLine("\n--- Revision de mantenimiento (pisos vacios) ---");
        bool encontroPisoVacio = false;

        for (int p = 0; p < PISOS; p++)
        {
            bool estaVacio = true;
            for (int h = 0; h < HABITACIONES; h++)
            {
                if (hotel[p, h] > 0)
                {
                    estaVacio = false;
                    break;
                }
            }

            if (estaVacio)
            {
                Console.WriteLine($"Piso {p} esta completamente vacio -> Enviar equipo de limpieza.");
                encontroPisoVacio = true;
            }
        }

        if (!encontroPisoVacio)
            Console.WriteLine("No hay pisos completamente vacios en este momento.");
    }

    // Busqueda VIP
    static void BusquedaVip(double[,] hotel)
    {
        double maxPrecio = 0;
        int vipPiso = -1;
        int vipHab = -1;

        for (int p = 0; p < PISOS; p++)
        {
            for (int h = 0; h < HABITACIONES; h++)
            {
                if (hotel[p, h] > maxPrecio)
                {
                    maxPrecio = hotel[p, h];
                    vipPiso = p;
                    vipHab = h;
                }
            }
        }

        if (vipPiso != -1)
            Console.WriteLine($"\nHabitacion VIP ocupada mas cara: Piso {vipPiso}, Habitacion {vipHab} (${maxPrecio:F2})");
        else
            Console.WriteLine("\nNo hay habitaciones ocupadas actualmente.");
    }

    static void MostrarMatriz(double[,] hotel)
    {
        Console.WriteLine("\n--- Estado actual de la matriz (0 = vacia) ---");
        for (int p = 0; p < PISOS; p++)
        {
            Console.Write($"Piso {p}: ");
            for (int h = 0; h < HABITACIONES; h++)
            {
                Console.Write($"[{h}:{hotel[p, h],6:F0}] ");
            }
            Console.WriteLine();
        }
    }
}
