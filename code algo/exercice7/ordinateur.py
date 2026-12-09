class Materiel:
    ...

class Ordinateur(Materiel):

    def __init__(
        self,
        reference: str,
        marque: str,
        ram_go: int,
        processeur: str
    ):
        super().__init__(reference, "Ordinateur")

        self._marque = marque
        self._ram_go = ram_go
        self._processeur = processeur

    def calculer_tarif(self, nb_jours: int) -> float:
        return nb_jours * 10