import matplotlib.pyplot as plt
# Fait par chat gpt

# Lecture des données depuis le fichier
n = []
t = []

with open("temps_insertion.txt", "r") as f:
    for ligne in f:
        parts = ligne.split()
        if len(parts) == 2:
            n.append(int(parts[0]))
            t.append(float(parts[1]))

# Affichage avec Matplotlib
plt.figure(figsize=(8,5))
plt.plot(n, t, label="Temps moyen d'insertion", color='royalblue')
plt.xlabel("Taille de la liste (n)")
plt.ylabel("Temps moyen d'insertion (microsecondes)")
plt.title("Profil du temps d'insertion dans une Skip List")
plt.legend()
plt.grid(True)
plt.show()