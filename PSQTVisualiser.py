from matplotlib.colors import LinearSegmentedColormap
import matplotlib.pyplot as plt
import numpy as np

PSQT = np.array([
[-3,-17,0,-100,-22,10,50,10,
89,35,0,53,19,-50,-21,53,
55,45,99,57,71,60,87,77,
86,99,86,113,113,75,76,87,
111,123,95,136,186,178,120,87,
87,134,213,114,151,57,8,38,
144,169,180,279,241,222,124,34,
161,195,219,152,165,157,114,129,
]
])



base = plt.get_cmap('Blues_r')
trunc = LinearSegmentedColormap.from_list(
    'trunc_viridis', base(np.linspace(0, 0.6, 256))
)


PSQT = np.flipud(np.reshape(PSQT, [8, 8]))

plt.imshow(PSQT, cmap=trunc)

for (i, j), val in np.ndenumerate(PSQT):
    plt.text(j, i, f'{val}', ha='center', va='center', color='black')
plt.xticks(range(8), list('abcdefgh'))
plt.yticks(range(8), range(8, 0, -1))
plt.title("PSQT (Centipawns)")
plt.colorbar()
plt.show()
