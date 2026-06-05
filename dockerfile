FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

# Установка всех пакетов, включая tigervnc-common для vncpasswd
RUN apt-get update && apt-get install -y \
    sudo \
    wget \
    curl \
    git \
    gnupg \
    software-properties-common \
    xfce4 \
    xfce4-goodies \
    x11vnc \
    xvfb \
    novnc \
    websockify \
    tigervnc-common \
    build-essential \
    cmake \
    make \
    g++ \
    qt5-qmake \
    qtbase5-dev \
    qtbase5-dev-tools \
    qttools5-dev-tools \
    libqt5svg5-dev \
    libqt5opengl5-dev \
    libgl1-mesa-dev \
    openssh-server \
    net-tools \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# VS Code
RUN wget -qO- https://packages.microsoft.com/keys/microsoft.asc | gpg --dearmor > packages.microsoft.gpg \
    && install -o root -g root -m 644 packages.microsoft.gpg /etc/apt/trusted.gpg.d/ \
    && echo "deb [arch=amd64 signed-by=/etc/apt/trusted.gpg.d/packages.microsoft.gpg] https://packages.microsoft.com/repos/code stable main" > /etc/apt/sources.list.d/vscode.list \
    && apt-get update \
    && apt-get install -y code \
    && rm -rf /var/lib/apt/lists/*

# SSH
RUN echo 'root:root' | chpasswd && \
    sed -i 's/#PermitRootLogin prohibit-password/PermitRootLogin yes/' /etc/ssh/sshd_config && \
    sed -i 's/#PasswordAuthentication yes/PasswordAuthentication yes/' /etc/ssh/sshd_config && \
    sed -i 's/#X11Forwarding no/X11Forwarding yes/' /etc/ssh/sshd_config

# VNC пароль
RUN mkdir -p /root/.vnc && \
    x11vnc -storepasswd 1 /root/.vnc/passwd && \
    chmod 600 /root/.vnc/passwd

# Стартовый скрипт
ENV DONT_PROMPT_WSL_INSTALL=1

# Стартовый скрипт
RUN echo '#!/bin/bash\n\
    service ssh start\n\
    Xvfb :1 -screen 0 1920x1080x24 &\n\
    export DISPLAY=:1\n\
    startxfce4 &\n\
    x11vnc -display :1 -forever -shared -rfbauth /root/.vnc/passwd -rfbport 5901 &\n\
    websockify --web=/usr/share/novnc 6901 localhost:5901 &\n\
    sleep 3\n\
    code --no-sandbox --user-data-dir=/root/.config/Code --disable-gpu /app &\n\
    tail -f /dev/null\n' > /startup.sh && chmod +x /startup.sh

ENV QT_SELECT=qt5
ENV DISPLAY=:1

EXPOSE 5901 6901 22

ENTRYPOINT ["/startup.sh"]