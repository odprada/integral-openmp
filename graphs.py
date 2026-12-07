import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

GRAPH_DIR = Path(__file__).resolve().parent

FILES = {
    "Critical section": GRAPH_DIR / "results_critical.csv",
    "Reduction": GRAPH_DIR / "results_reduction.csv"
}

fig, axes = plt.subplots(2, 2, figsize=(13, 9))

for col, (name, file) in enumerate(FILES.items()):
    df = pd.read_csv(
        file,
        header=None,
        names=['N', 'p', 'result', 'time']
    )

    df = (df.groupby(['N', 'p'], as_index=False)
            .agg(time=('time', 'mean'), result=('result', 'mean'))
            .sort_values(['N', 'p'])
            .reset_index(drop=True))

    t1 = df[df['p'] == 1].set_index('N')['time']
    df['Ts'] = df['N'].map(t1)

    df['speedup'] = df['Ts'] / df['time']
    df['efficiency'] = df['speedup'] / df['p']

    p_vals = sorted(df['p'].unique())

    ax_speedup = axes[0, col]
    ax_eff = axes[1, col]

    for n, group in df.groupby('N'):
        ax_speedup.plot(
            group['p'], group['speedup'],
            marker='o', label=f"N={n}"
        )

        ax_eff.plot(
            group['p'], group['efficiency'],
            marker='o', label=f"N={n}"
        )

    # Ideal references
    ax_speedup.plot(p_vals, p_vals, 'k--', label='Ideal (p)')
    ax_eff.axhline(1.0, color='k', linestyle='--', label='Ideal (1)')

    # Speedup graph
    ax_speedup.set_title(f'Speedup - {name}')
    ax_speedup.set_xlabel('p')
    ax_speedup.set_ylabel('Speedup')
    ax_speedup.set_xticks(p_vals)
    ax_speedup.grid(True)
    ax_speedup.legend()

    # Efficiency graph
    ax_eff.set_title(f'Efficiency - {name}')
    ax_eff.set_xlabel('p')
    ax_eff.set_ylabel('Efficiency')
    ax_eff.set_xticks(p_vals)
    ax_eff.grid(True)
    ax_eff.legend()

plt.tight_layout()
plt.show()