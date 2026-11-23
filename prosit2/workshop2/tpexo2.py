from typing import Self


class Exemplaire:
    def __init__(self, numero: int):
        # On refuse True / False : en Python, bool est un sous-type de int !
        if isinstance(numero, bool) or not isinstance(numero, int):
            raise TypeError("numero doit être un entier")
        if numero <= 0:
            raise ValueError("numero doit être strictement positif")

        self._numero = numero
        self._disponible = True
        self._nombre_emprunts = 0

    @property
    def numero(self):
        return self._numero

    @property
    def disponible(self):
        return self._disponible

    @property
    def nombre_emprunts(self):
        return self._nombre_emprunts

    def emprunter(self) -> bool:
        if self._disponible:
            self._disponible = False
            self._nombre_emprunts += 1
            return True
        return False

    def rendre(self) -> bool:
        if not self._disponible:
            self._disponible = True
            return True
        return False
    
    def __str__(self):
        etat = "disponible" if self._disponible else "emprunté"
        return f"Exemplaire n°{self._numero} - {etat}"

    def __repr__(self):
        return f"Exemplaire(numero={self._numero!r}, disponible={self._disponible!r}, nombre_emprunts={self._nombre_emprunts!r})"


# Techniquement possible mais INTERDIT par convention :
# ex._disponible = False

ex = Exemplaire(1)
assert ex.numero == 1
assert ex.disponible is True
assert ex.nombre_emprunts == 0
succes = ex.emprunter()
assert succes is True
assert ex.disponible is False
assert ex.nombre_emprunts == 1
second = ex.emprunter()
assert second is False
assert ex.nombre_emprunts == 1
retour = ex.rendre()
assert retour is True
assert ex.disponible is True
print(ex)
print(repr(ex))

try:
            ex.disponible = True
            print("PROBLÈME : disponible a été modifié !")
except AttributeError as e:
            print("Refusé :", e)

class Livre:
    def __init__(self, titre: str, auteur: str, isbn: str):
        self._inscrit = False
        self._titre = self._valider(titre, "titre")
        self._auteur = self._valider(auteur, "auteur")
        self._isbn = self._valider(isbn, "isbn")
        self._exemplaires: list[Exemplaire] = []  # NOUVEAU

    @property
    def titre(self):
        return self._titre

    @property
    def auteur(self):
        return self._auteur

    @property
    def isbn(self):
        return self._isbn

    def _valider(self, valeur, nom):
        if not isinstance(valeur, str) or not valeur.strip():
            raise ValueError(f"{nom} ne peut pas être vide")
        return valeur.strip()

    def ajouter_exemplaire(self, numero: int) -> Exemplaire:
            if self.chercher_exemplaire(numero) is not None:
              raise ValueError(f"Exemplaire n°{numero} existe déjà")
            
            ex = Exemplaire(numero)
            self._exemplaires.append(ex)

            return ex

    def chercher_exemplaire(self, numero: int) -> Exemplaire | None:
        for ex in self._exemplaires:
            if ex.numero == numero:
                return ex
        return None

    def total_exemplaires(self) -> int:
        return len(self._exemplaires)

    def exemplaires_disponibles(self) -> list[Exemplaire]:
        return [ex for ex in self._exemplaires if ex.disponible]

    def nombre_exemplaires_disponibles(self) -> int:
        return len(self.exemplaires_disponibles())

    def emprunter_exemplaire(self) -> int | None:
        for ex in self._exemplaires:
            if ex.disponible:
                ex.emprunter()  # délégation
                return ex.numero
        return None

    def rendre_exemplaire(self, numero: int) -> bool:
        ex = self.chercher_exemplaire(numero)
        if ex is None:
            raise ValueError(f"Exemplaire n°{numero} inconnu")
        return ex.rendre()  # délégation

class Bibliotheque:
    def __init__(self, nom: str):
        if not isinstance(nom, str) or not nom.strip():
            raise ValueError("nom ne peut pas être vide")
        self._nom = nom.strip()
        self._livres: list[Livre] = []

    @property
    def nom(self):
        return self._nom

    def ajouter_livre(self, livre: Livre) -> None:
        if not isinstance(livre, Livre):
            raise TypeError("attendu un objet Livre")

        for l in self._livres:
            if l.isbn == livre.isbn:
                raise ValueError(f"ISBN déjà présent : {livre.isbn}")
            if l.titre.strip().lower() == livre.titre.strip().lower():
                raise ValueError(f"Titre déjà présent : {livre.titre}")

        livre._inscrit = True  # gel du titre
        self._livres.append(livre)

    def total_livres(self) -> int:
        return len(self._livres)

    def chercher_par_isbn(self, isbn: str) -> Livre | None:
        for l in self._livres:
            if l.isbn == isbn:
                return l
        return None

    def chercher_livre_par_titre(self, titre: str) -> Livre | None:
        titre_clean = titre.strip().lower()
        for l in self._livres:
            if l.titre.strip().lower() == titre_clean:
                return l
        return None

    def livres_disponibles(self) -> list[Livre]:
        return [l for l in self._livres if l.nombre_exemplaires_disponibles() >= 1]

    def emprunter_livre(self, titre: str) -> int | None:
        livre = self.chercher_livre_par_titre(titre)
        if livre is None:
            raise ValueError(f"Titre inconnu : {titre}")
        if livre.nombre_exemplaires_disponibles() == 0:
            return None
        return livre.emprunter_exemplaire()  # délégation

    def rendre_livre(self, titre: str, numero: int) -> bool:
        livre = self.chercher_livre_par_titre(titre)
        if livre is None:
            raise ValueError(f"Titre inconnu : {titre}")
        return livre.rendre_exemplaire(numero)  # délégation, ValueError si numéro inconnu

biblio = Bibliotheque("CESI")
dune = Livre("Dune", "Frank Herbert", "9780441172719")
orwell = Livre("1984", "George Orwell", "9780451524935")
dune.ajouter_exemplaire(1)
dune.ajouter_exemplaire(2)
orwell.ajouter_exemplaire(1)  # Numéro 1 autorisé : autre livre
biblio.ajouter_livre(dune)
biblio.ajouter_livre(orwell)
assert biblio.total_livres() == 2
assert dune.total_exemplaires() == 2
assert dune.nombre_exemplaires_disponibles() == 2
assert orwell.nombre_exemplaires_disponibles() == 1
assert len(biblio.livres_disponibles()) == 2
n1 = biblio.emprunter_livre("Dune")
assert n1 == 1
assert dune.chercher_exemplaire(1).disponible is False
assert dune.nombre_exemplaires_disponibles() == 1
n2 = biblio.emprunter_livre("  dUnE  ")
assert n2 == 2
assert dune.nombre_exemplaires_disponibles() == 0
assert biblio.emprunter_livre("Dune") is None
assert len(biblio.livres_disponibles()) == 1
retour = biblio.rendre_livre("Dune", 1)
assert retour is True
assert dune.nombre_exemplaires_disponibles() == 1
assert biblio.emprunter_livre("Dune") == 1
assert dune.nombre_exemplaires_disponibles() == 0
print("Q6 OK")

assert biblio.chercher_livre_par_titre("dune") is dune
assert biblio.chercher_par_isbn(dune.isbn) is dune
print("Q7 OK : c'est le même objet")

try:
    biblio.ajouter_livre(Livre("  DUNE  ", "Autre", "9999999999999"))
    print("PROBLÈME : doublon titre accepté")
except ValueError as e:
    print("Titre doublon refusé :", e)

try:
    biblio.ajouter_livre(Livre("Autre titre", "Autre", "9780441172719"))
    print("PROBLÈME : doublon ISBN accepté")
except ValueError as e:
    print("ISBN doublon refusé :", e)