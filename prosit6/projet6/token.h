#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum TypeToken
{
    ENTIER,
    OPERATEUR,
    PARENTHESE
};

class Token
{
private:

    TypeToken type;
    std::string valeur;

public:

    Token(
        TypeToken type,
        std::string valeur);

    TypeToken getType() const;

    std::string getValeur() const;
};

#endif