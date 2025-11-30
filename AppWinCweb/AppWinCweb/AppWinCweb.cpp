// AppWinCweb.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>

#include "ThreadAppSafe.h"


static std::atomic <int> glob_file_counter{ 0 };
static std::mutex count_mutex;

void execute_file(ThreadAppSafe <int>& ts, const std::string& command) {

    FILE* fpipe = _popen(command.c_str(), "r");
    if (!fpipe) {

        std::lock_guard<std::mutex> lk(count_mutex);
        return;
    }

    char buffer[1021];
    int j = 0;
    while (fgets(buffer, sizeof(buffer), fpipe)) {

        std::lock_guard<std::mutex> lk(count_mutex);
        std::cout << "EXEC" << buffer;
        ts.push(j);
        j++;
        glob_file_counter++;
    }
    _pclose(fpipe);
}


int main()
{
    std::cout << "Hello World!\n";
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
