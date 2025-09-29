FROM gcc:12

WORKDIR /app
COPY src/ ./src

# Сборка основного приложения
RUN g++ -std=c++17 src/main.cpp src/matrix.cpp -o matrix_calculator

CMD ["./matrix_calculator"]