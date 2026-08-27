FROM debian:trixie-slim

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        gdb \
        valgrind \
        git \
        ca-certificates \
        less \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --create-home --shell /bin/bash --uid 1000 aluno

RUN echo 'PS1="\[\e[1;32m\]BernardoHolanda\[\e[0m\]:\[\e[1;34m\]\w\[\e[0m\]\$ "' \
        >> /home/aluno/.bashrc

WORKDIR /AEDII
