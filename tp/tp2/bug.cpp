#include <iostream>
#include <vector>

double moyenne(const std::vector<double>& notes)
{
    double somme = 0.0;
    for (std::size_t i = 0; i < notes.size(); ++i) {
        somme += notes[i];
    }
    return somme / static_cast<double>(notes.size());
}

int main()
{
    std::vector<double> notes{12.0, 14.0, 16.0};
    std::cout << "Moyenne : " << moyenne(notes) << '\n';
}
