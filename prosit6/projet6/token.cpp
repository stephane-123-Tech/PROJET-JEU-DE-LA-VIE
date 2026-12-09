#include "token.h"

Token::Token(
    TypeToken type,
    std::string valeur)
    :
    type(type),
    valeur(valeur)
{
}

TypeToken Token::getType() const
{
    return type;
}

std::string Token::getValeur() const
{
    return valeur;
}