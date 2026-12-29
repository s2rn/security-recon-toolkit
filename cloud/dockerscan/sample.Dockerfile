FROM ubuntu:latest

ENV API_KEY=sk_live_abc123def456
ENV DB_PASSWORD=hunter2

ADD http://example.com/setup.sh /tmp/setup.sh
RUN chmod 777 /tmp/setup.sh
RUN /tmp/setup.sh

USER root

EXPOSE 22
CMD ["python", "app.py"]
