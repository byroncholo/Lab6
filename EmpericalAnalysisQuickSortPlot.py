import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Read CSV
df = pd.read_csv("quicksort_results.csv")

# Detect time column
if "AverageTimeMilliseconds" in df.columns:
    time_col = "AverageTimeMilliseconds"
elif "TimeMilliseconds" in df.columns:
    time_col = "TimeMilliseconds"
else:
    raise ValueError("No valid time column found in CSV.")

# Data
n = df["InputSize"].to_numpy(dtype=float)
t = df[time_col].to_numpy(dtype=float)

# Theoretical functions
f_nlogn = n * np.log2(n)
f_n2 = n**2

# Least-squares fitted constants
c_nlogn = np.dot(t, f_nlogn) / np.dot(f_nlogn, f_nlogn)
c_n2 = np.dot(t, f_n2) / np.dot(f_n2, f_n2)

# Fitted curves
fit_nlogn = c_nlogn * f_nlogn
fit_n2 = c_n2 * f_n2

# Plot
plt.figure(figsize=(10, 6))
plt.plot(n, t, 'o-', label="Empirical Time (ms)")
plt.plot(n, fit_n2, label=r"Best fit $c\,n^2$")
plt.plot(n, fit_nlogn, label=r"Best fit $c\,n\log_2 n$")

plt.xlabel("Input Size")
plt.ylabel("Time (milliseconds)")
plt.title("Quick Sort: Empirical Time vs Fitted Theoretical Curves")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.show()