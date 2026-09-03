import time

vetor_de_n = eval(input())

def MultMatriz(A, B, C, n):
 for i in range(n):
  for j in range(n):
   for k in range(n):
    C[i][j] += A[i][k] * B[k][j]

def solve(vetor_de_n):
 for n in vetor_de_n:
  A = [[0 for j in range(n)] for i in range(n)]
  B = [[0 for j in range(n)] for i in range(n)]
  C = [[0 for j in range(n)] for i in range(n)]
  
  start_time = time.perf_counter()
  MultMatriz(A, B, C, n)
  end_time = time.perf_counter()
  
  print(end_time - start_time)

solve(vetor_de_n)