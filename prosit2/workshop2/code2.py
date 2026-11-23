class Bibliotheque:
    def __init__(self, nom: str):
        if not isinstance(nom, str) or not nom.strip():
            raise ValueError("nom ne peut pas être vide")
        self._nom = nom.strip()
        self._livres: list[Livre] = []

    @property
    def nom(self):
        return self._nom

