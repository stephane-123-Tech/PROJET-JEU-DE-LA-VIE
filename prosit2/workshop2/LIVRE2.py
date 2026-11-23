class Livre:
    def __init__(self, titre: str, auteur: str, isbn: str):
        self._inscrit = False
        self._titre = self._valider(titre, "titre")
        self._auteur = self._valider(auteur, "auteur")
        self._isbn = self._valider(isbn, "isbn")

    def _valider(self, valeur, nom):
        if not isinstance(valeur, str) or not valeur.strip():
            raise ValueError(f"{nom} ne peut pas être vide")
        return valeur.strip()

    @property
    def titre(self):
        return self._titre

    @titre.setter
    def titre(self, valeur):
        if self._inscrit:
            raise ValueError("titre non modifiable après ajout au catalogue")
        self._titre = self._valider(valeur, "titre")

    @property
    def auteur(self):
        return self._auteur

    @property
    def isbn(self):
        return self._isbn

    def __str__(self):
        return f"{self.titre} - {self.auteur} (ISBN : {self.isbn})"

    def __repr__(self):
        return f"Livre(titre={self.titre!r}, auteur={self.auteur!r}, isbn={self.isbn!r})"

# --- TESTS : tout ça doit être collé à GAUCHE, sans indentation ---
livre = Livre("Dune", "Frank Herbert", "978-2-07-036002-4")
print(livre)
print(repr(livre))

livre.titre = "Dune - Tome 1"
assert livre.titre == "Dune - Tome 1"

try:
    livre.titre = "   "
except ValueError:
    pass
assert livre.titre == "Dune - Tome 1"

try:
    livre.isbn = "123"
    print("PROBLÈME : l'ISBN a été modifié !")
except AttributeError as e:
    print("Refusé :", e)

print(livre.isbn)

