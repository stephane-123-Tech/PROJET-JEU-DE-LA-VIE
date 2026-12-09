from abc import ABC, abstractmethod
from exemplaire import Exemplaire


class Materiel(ABC):

    def __init__(self, reference: str, nom: str):
        if not reference:
            raise ValueError("La référence ne peut pas être vide")

        if not nom:
            raise ValueError("Le nom ne peut pas être vide")

        self._reference = reference
        self._nom = nom
        self._exemplaires = []

    @property
    def reference(self):
        return self._reference

    @property
    def nom(self):
        return self._nom

    @abstractmethod
    def calculer_tarif(self, nb_jours: int) -> float:
        pass

    def ajouter_exemplaire(self, identifiant: str):

        for ex in self._exemplaires:
            if ex.identifiant == identifiant:
                raise ValueError("Identifiant déjà utilisé pour ce matériel")

        self._exemplaires.append(Exemplaire(identifiant))

    def nombre_exemplaires_disponibles(self):

        return sum( 1 for ex in self._exemplaires if ex.disponible )

    def emprunter_exemplaire(self):

        for ex in self._exemplaires:
            if ex.disponible:
                ex.emprunter()
                return ex

        return None

    def rendre_exemplaire(self, identifiant: str):

        for ex in self._exemplaires:
            if ex.identifiant == identifiant:
                ex.rendre()
                return

        raise ValueError("Identifiant inconnu")