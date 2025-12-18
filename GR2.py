import matplotlib.pyplot as plt
import numpy as np

# Данные для монотонного вставления (примерные, на основе теории и экспериментов)
data = {
    100:  [100, 7, 8],
    200:  [200, 8, 9],
    500:  [500, 10, 11],
    1000: [1000, 13, 14],
    2000: [2000, 15, 16],
    5000: [5000, 18, 19],
    10000:[10000, 20, 21]
}

sizes = list(data.keys())
bst_heights = [v[0] for v in data.values()]
avl_heights = [v[1] for v in data.values()]
rb_heights = [v[2] for v in data.values()]

plt.figure(figsize=(10,6))
plt.plot(sizes, bst_heights, marker='o', label='BST', color='red')
plt.plot(sizes, avl_heights, marker='s', label='AVL', color='green')
plt.plot(sizes, rb_heights, marker='^', label='Red-Black', color='blue')

plt.xlabel('Число ключей (n)')
plt.ylabel('Высота дерева')
plt.title('Зависимость высоты деревьев от числа ключей (монотонно возрастающие)')
plt.legend()
plt.grid(True)
plt.show()
