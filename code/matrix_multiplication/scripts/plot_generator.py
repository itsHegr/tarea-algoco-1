import pandas as pd
import matplotlib.pyplot as plt
import os

# Rutas
DATA_FILE = "code/matrix_multiplication/data/measurements/mediciones_matrix_multiplication.txt"
PLOTS_DIR = "code/matrix_multiplication/data/plots"

# Crear carpeta de plots si no existe
os.makedirs(PLOTS_DIR, exist_ok=True)

# Leer datos
df = pd.read_csv(DATA_FILE)

# Extraer tamaño n desde el nombre del archivo
def extraer_n(archivo):
    try:
        return int(archivo.split('_')[0])
    except ValueError:
        return None

df["n"] = df["archivo"].apply(extraer_n)
df = df.dropna(subset=["n"])

# -------- TIEMPO de ejecución (n vs algoritmo) --------
for n in sorted(df["n"].unique()):
    df_n = df[df["n"] == n]
    plt.figure(figsize=(8, 6))
    plt.bar(df_n["algoritmo"], df_n["tiempo_microsegundos"] / 1e6, color="skyblue")
    plt.title(f"Tiempo de ejecución para n = {int(n)}")
    plt.ylabel("Tiempo (segundos)")
    plt.xlabel("Algoritmo")
    plt.xticks(rotation=30, ha="right")
    plt.grid(axis="y", linestyle="--", alpha=0.6)
    plt.tight_layout()
    plt.savefig(f"{PLOTS_DIR}/matrix_tiempo_n_{int(n)}.png")
    plt.close()

# -------- MEMORIA usada (n vs algoritmo) --------
for n in sorted(df["n"].unique()):
    df_n = df[df["n"] == n]
    plt.figure(figsize=(8, 6))
    plt.bar(df_n["algoritmo"], df_n["memoria_KB"], color="salmon")
    plt.title(f"Memoria usada para n = {int(n)}")
    plt.ylabel("Memoria (KB)")
    plt.xlabel("Algoritmo")
    plt.xticks(rotation=30, ha="right")
    plt.grid(axis="y", linestyle="--", alpha=0.6)
    plt.tight_layout()
    plt.savefig(f"{PLOTS_DIR}/matrix_memoria_n_{int(n)}.png")
    plt.close()

print("Gráficos de tiempo y memoria generados exitosamente para multiplicación de matrices!!!")
