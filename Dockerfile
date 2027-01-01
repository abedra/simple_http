FROM ubuntu:27.04
RUN apt-get update \
    && apt-get install -y --no-install-recommends build-essential cmake libcurl4-openssl-dev catch2 nlohmann-json3-dev python3 python3-flask ca-certificates \
    && rm -rf /var/lib/apt/lists/*
