# ========== Runtime-образ ==========
FROM ubuntu:24.04

# Runtime-зависимости userver (минимум; уточните по `ldd` вашего бинарника)
RUN apt-get update && apt-get install -y --no-install-recommends \
    python3 \
    python3-pip \
    python3-dev \
    libpq-dev \
    python3-psycopg2 \
    libpq5 \
    libatomic1 \
    libboost-atomic1.83.0 \
    libboost-chrono1.83.0 \
    libboost-filesystem1.83.0 \
    libboost-iostreams1.83.0 \
    libboost-locale1.83.0 \
    libboost-program-options1.83.0 \
    libboost-stacktrace1.83.0 \
    libboost-thread1.83.0 \
    libcctz2 \
    libcrypto++8t64 \
    libcurl4 \
    libev4t64 \
    libfmt9 \
    libicu74 \
    libldap2 \
    libnghttp2-14 \
    libre2-10 \
    librtmp1 \
    libssl3t64 \
    liburing2 \
    libyaml-cpp0.8 \
    libzstd1 \
    libbz2-1.0 \
    liblzma5 \
    libgmp10 \
    libgnutls30t64 \
    libnettle8t64 \
    libhogweed6t64 \
    libp11-kit0 \
    libpsl5t64 \
    libsasl2-2 \
    libssh-4 \
    libtasn1-6 \
    libunistring5 \
    libidn2-0 \
    libffi8 \
    libcom-err2 \
    libgssapi-krb5-2 \
    libk5crypto3 \
    libkrb5-3 \
    libkrb5support0 \
    libkeyutils1 \
    libbrotli1 \
    libubsan1 \
    gcc \
    ca-certificates \
    && pip3 install --no-cache-dir --break-system-packages yandex-pgmigrate \
    && rm -rf /var/lib/apt/lists/*

# Non-root пользователь (гигиена)
RUN useradd --system --create-home --shell /usr/sbin/nologin appuser

WORKDIR /app

# Копируем уже собранный бинарник (путь поправьте под свой build dir)
COPY --chown=appuser:appuser build_debug/cinema_booking_service /app/service
COPY --chown=appuser:appuser configs /app/configs
COPY --chown=appuser:appuser migrations.yml /app/migrations.yml
COPY --chown=appuser:appuser migrations /app/migrations

USER appuser

EXPOSE 8080

ENV USERVER_ENABLE_STACK_USAGE_MONITOR=0

CMD ["/app/service", "--config", "/app/configs/static_config.yaml", "--config_vars", "/app/configs/config_vars.yaml"]
