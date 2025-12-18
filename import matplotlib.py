import matplotlib.pyplot as plt

# Данные, которые вы получите из эксперимента C++
# Формат: n : (BST_height, AVL_height, RB_height)
data = {
    100:  [17.8, 7.0, 8.4],
    200:  [23.4, 8.5, 9.5],
    500:  [36.2, 10.7, 11.5],
    1000: [50.6, 13.1, 13.8],
    2000: [70.2, 15.4, 16.1],
    5000: [106.8, 18.9, 19.6],
    10000:[152.4, 22.0, 23.1]
}

sizes = list(data.keys())
bst_heights = [v[0] for v in data.values()]
avl_heights = [v[1] for v in data.values()]
rb_heights = [v[2] for v in data.values()]

plt.figure(figsize=(10,6))
plt.plot(sizes, bst_heights, marker='o', label='BST')
plt.plot(sizes, avl_heights, marker='s', label='AVL')
plt.plot(sizes, rb_heights, marker='^', label='Red-Black')

plt.xlabel('Число ключей (n)')
plt.ylabel('Высота дерева')
plt.title('Зависимость высоты деревьев от числа ключей (случайное распределение)')
plt.legend()
plt.grid(True)
plt.show()
