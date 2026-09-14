# 數學背景

## Stencil 運算

Stencil 會根據鄰近格點的值更新每個 grid cell。以 2D 熱方程為例，每個內部格點取決於自身與上下左右四個直接相鄰的格點。

離散更新式：

```text
u_next[i,j] = u[i,j] + alpha * (
    u[i-1,j] + u[i+1,j] + u[i,j-1] + u[i,j+1] - 4*u[i,j]
)
```

這種模式常見於熱擴散、波傳播、影像濾波與許多 PDE solver。

## Poisson 方程

連續形式：

```text
laplacian(u) = f
```

離散化之後會變成：

```text
A*x = b
```

`A` 是 sparse matrix，因為每個 grid point 只會與鄰近的 grid point 互動。

## 區域分解（Domain Decomposition）

處理大型 grid 時，可以將整個 domain 切成多個 subdomain。每張 GPU 負責一個 subdomain，而相鄰的 subdomain 會交換邊界資料，這些資料通常稱為 halo cells。

核心取捨：

```text
更多 GPU -> 每張 GPU 的運算量減少，但通訊成本增加
```

因此 multi-GPU scaling 必須實際測量，不能直接假設會變快。
