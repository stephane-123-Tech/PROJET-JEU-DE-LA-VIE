class Livre:
    def __init__(self, titre: str, auteur: str, isbn: str):
        self._inscrit = False
        self._titre = self._valider(titre, "titre")
        self._auteur = self._valider(auteur, "auteur")
        self._isbn = self._valider(isbn, "isbn")

    @staticmethod
    def _valider(valeur: str, nom: str) -> str:
        if not isinstance(valeur, str) or not valeur.strip():
            raise ValueError(f"{nom} ne peut pas être vide")
        return valeur.strip()
    @property
    def titre(self) -> str:
        return self._titre

    @titre.setter
    def titre(self, nouveau_titre: str):
        if self._inscrit:
            raise AttributeError("Titre non modifiable : déjà inscrit au catalogue")
        self._titre = self._valider(nouveau_titre, "titre")

    @property
    def auteur(self) -> str:
        return self._auteur

    @property
    def isbn(self) -> str:
        return self._isbn

    def __str__(self) -> str:
        return f"{self._titre} - {self._auteur} (ISBN : {self._isbn})"

    def __repr__(self) -> str:
        return f"Livre(titre={self._titre!r}, auteur={self._auteur!r}, isbn={self._isbn!r})"
    try:
        Livre.isbn = "123"
        print("PROBLÈME : l'ISBN a été modifié !")
    except AttributeError as e:
        print("Refusé :", e)

    print(livre.isbn)
 
livre = Livre("Dune", "Frank Herbert", "978-2-266-12345-6")

try:
    livre.titre = "   "  
except ValueError as e:
    print("Refusé :", e)

print(livre.titre)  