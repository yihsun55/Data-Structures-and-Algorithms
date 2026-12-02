import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("result.csv", encoding="utf-16", sep=",")


df.columns = df.columns.str.strip()
df.columns = df.columns.str.replace("\ufeff", "")
df.columns = df.columns.str.replace(r"\s+", "", regex=True)

print(df.columns.tolist())  

orders = ["Ascending", "Random", "Descending"]

for ord in orders:
    subset = df[df["Order"] == ord]

    plt.figure(figsize=(8, 5))
    plt.plot(subset["Size"], subset["Insertion(ms)"], marker="o", label="Insertion Sort")
    plt.plot(subset["Size"], subset["Merge(ms)"], marker="o", label="Merge Sort")

    plt.xlabel("Input Size")
    plt.ylabel("Execution Time (ms)")
    plt.title(f"{ord} Order")
    plt.legend()
    plt.grid(True)

    plt.savefig(f"{ord.lower()}_plot.png")
    plt.show()
