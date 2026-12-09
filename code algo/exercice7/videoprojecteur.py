class Materiel:
    ...

class Videoprojecteur(Materiel):

    def __init__(
        self,
        reference: str,
        resolution: str,
        luminosite_lumens: int
    ):
        super().__init__(
            reference,
            "Vidéoprojecteur"
        )

        self._resolution = resolution
        self._luminosite_lumens = luminosite_lumens

    def calculer_tarif(self, nb_jours: int) -> float:
        return nb_jours * 15