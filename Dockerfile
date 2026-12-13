# ========== Runtime-образ ==========

FROM minimal-userver-runner:latest

WORKDIR /app

COPY --chown=appuser:appuser build_debug/cinema_booking_service /app/service
COPY --chown=appuser:appuser configs /app/configs
COPY --chown=appuser:appuser migrations.yml /app/migrations.yml
COPY --chown=appuser:appuser migrations /app/migrations

USER appuser

EXPOSE 8080

ENV USERVER_ENABLE_STACK_USAGE_MONITOR=0

CMD ["/app/service", "--config", "/app/configs/static_config.yaml", "--config_vars", "/app/configs/config_vars.testing.yaml"]
