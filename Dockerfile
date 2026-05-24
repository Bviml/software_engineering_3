FROM ghcr.io/userver-framework/ubuntu-22.04-userver-pg:latest

WORKDIR /app
COPY . .
RUN cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build

CMD ["./build/fitness-api", "--config", "configs/static_config.yaml", "--config_vars", "configs/config_vars.yaml"]

