import pandas as pd
import matplotlib.pyplot as plt

files = ["berlin52", "kroA100", "kroA200", "pcb442"]
configs = ["Standard", "Elitism", "Adaptive"]
Gd = 100

# 1. Convergence curves: average best length per generation (30 runs)
for f in files:
    df = pd.read_csv("results/convergence_" + f + ".csv")
    plt.figure(figsize=(8, 5))
    for c in configs:
        plt.plot(df["generation"], df[c], label=c)
    plt.yscale("log")
    plt.xlabel("Generation")
    plt.ylabel("Average best tour length (log scale)")
    plt.title("Convergence on " + f)
    plt.legend()
    plt.savefig("results/convergence_" + f + ".png", dpi=150)
    plt.close()

# 2. Comparison of the three GAs: final average length per instance
#    (last generation of the convergence file = mean of the 30 final results)
plt.figure(figsize=(9, 5))
width = 0.25
for j, c in enumerate(configs):
    vals = []
    for f in files:
        df = pd.read_csv("results/convergence_" + f + ".csv")
        # normalize by Standard so all instances fit on one chart
        vals.append(df[c].iloc[-1] / df["Standard"].iloc[-1])
    plt.bar([i + j * width for i in range(4)], vals, width, label=c)
plt.xticks([i + width for i in range(4)], files)
plt.ylabel("Final mean length / Standard final mean")
plt.axhline(1.0, color="black", linewidth=0.8)
plt.ylim(0.8, 1.2)
plt.title("Comparison of the GA configurations")
plt.legend(loc="upper left")
plt.savefig("results/comparison.png", dpi=150)
plt.close()

# 3. Dynamic recovery: average over the 9 environment changes
#    value at offset g (relative to the change) divided by the value just before the change
before, after = 5, 60
for f in files:
    df = pd.read_csv("results/convergence_" + f + ".csv")
    plt.figure(figsize=(8, 5))
    for c in configs:
        curves = []
        for t in range(1, 10):
            change = t * Gd
            base = df[c].iloc[change - 1]
            curves.append([df[c].iloc[change + o] / base for o in range(-before, after)])
        avg = [sum(col) / len(col) for col in zip(*curves)]
        style = "--" if c == "Adaptive" else "-"
        plt.plot(range(-before, after), avg, style, label=c)
    plt.axvline(0, color="gray", linestyle="--")
    plt.xlabel("Generations after environment change")
    plt.ylabel("Best length / best length before change")
    plt.title("Recovery after environment change: " + f)
    plt.legend()
    plt.savefig("results/recovery_" + f + ".png", dpi=150)
    plt.close()

# 4. Best tours (best of 30 runs), one figure per instance, 3 panels
lengths = pd.read_csv("results/best_lengths.csv")
for f in files:
    fig, axes = plt.subplots(1, 3, figsize=(15, 5))
    for ax, c in zip(axes, configs):
        t = pd.read_csv("results/tour_" + f + "_" + c + ".csv")
        xs = list(t["x"]) + [t["x"].iloc[0]]
        ys = list(t["y"]) + [t["y"].iloc[0]]
        L = lengths[(lengths["instance"] == f) & (lengths["config"] == c)]["best_length"].iloc[0]
        ax.plot(xs, ys, "-o", markersize=2, linewidth=0.8)
        ax.set_title(c + " (length " + str(round(L)) + ")")
        ax.set_aspect("equal")
    fig.suptitle("Best tour of 30 runs: " + f)
    plt.savefig("results/tours_" + f + ".png", dpi=150)
    plt.close()

print("Done. Check the results folder for .png files.")