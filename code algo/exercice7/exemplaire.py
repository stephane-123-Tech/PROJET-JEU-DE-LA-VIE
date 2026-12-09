class Exemplaire:

    def __init__(self, identifiant: str, disponible: bool = True):

        if not identifiant:
            raise ValueError(
                "Identifiant obligatoire"
            )

        self._identifiant = identifiant
        self._disponible = disponible

    @property
    def identifiant(self):
        return self._identifiant

    @property
    def disponible(self):
        return self._disponible

    def emprunter(self) -> bool:

        if not self._disponible:
            return False

        self._disponible = False
        return True

    def rendre(self) -> bool:

        if self._disponible:
            return False

        self._disponible = True
        return True