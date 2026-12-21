from matplotlib.colors import LinearSegmentedColormap
import matplotlib.pyplot as plt
import numpy as np

PSQT = np.array([
[-38,-53,-26,-7,-18,-5,-75,-96,
-55,-27,-4,22,23,11,-25,-46,
-52,-33,14,30,33,27,-8,-18,
-61,-29,5,39,46,40,9,0,
-48,-18,3,28,28,34,11,10,
-39,-17,13,2,28,33,25,14,
-37,-23,-19,0,-7,10,20,14,
-99,-44,-47,-31,-36,-20,-23,-54,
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
