#include

class Fraction
{
private:
    int numerateur;
    int denominateur;

public:

    // Constructeur par défaut
    Fraction()
    {
        numerateur = 1;
        denominateur = 1;
    }

    // Constructeur avec paramètres
    Fraction(int num, int den)
    {
        numerateur = num;
        denominateur = den;
    }

    // Getters
    int getNumerateur()
    {
        return numerateur;
    }

    int getDenominateur()
    {
        return denominateur;
    }

    // Addition
    Fraction add(Fraction f)
    {
        return Fraction(
            numerateur * f.denominateur +
            f.numerateur * denominateur,
            denominateur * f.denominateur
        );
    }

    // Soustraction
    Fraction minus(Fraction f)
    {
        return Fraction(
            numerateur * f.denominateur -
            f.numerateur * denominateur,
            denominateur * f.denominateur
        );
    }

    // Multiplication
    Fraction multiply(Fraction f)
    {
        return Fraction(
            numerateur * f.numerateur,
            denominateur * f.denominateur
        );
    }

    // Division
    Fraction divide(Fraction f)
    {
        return Fraction(
            numerateur * f.denominateur,
            denominateur * f.numerateur
        );
    }

    void simplify()
    {

    int a = numerateur;
    int b = denominateur;

    while (b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }

    numerateur /= a;
    denominateur /= a;
 }
};