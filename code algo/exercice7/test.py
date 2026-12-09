from ordinateur import Ordinateur


pc = Ordinateur(
    "PC001",
    "Lenovo",
    16,
    "i7"
)

print(pc)
print(type(pc))

pc.ajouter_exemplaire("EX001")
pc.ajouter_exemplaire("EX002")

ex = pc.emprunter_exemplaire()

assert ex is not None

assert pc.nombre_exemplaires_disponibles() == 1

pc.rendre_exemplaire("EX001")