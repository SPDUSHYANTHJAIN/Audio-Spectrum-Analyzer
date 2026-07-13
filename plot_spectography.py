import numpy as np
import matplotlib.pyplot as plt

# Load spectrogram data
data = np.loadtxt("spectrogram.csv", delimiter=",")

plt.figure(figsize=(12, 6))

plt.imshow(
    data,
    aspect='auto',
    origin='lower',
    cmap='inferno'
)

plt.colorbar(label="Magnitude")
plt.xlabel("Time Frame")
plt.ylabel("Frequency Bin")
plt.title("Audio Spectrogram")

plt.tight_layout()
plt.show()