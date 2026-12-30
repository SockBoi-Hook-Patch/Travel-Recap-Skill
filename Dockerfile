FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends python3 python3-numpy python3-scipy g++ ffmpeg libcairo2 libpango-1.0-0 libpangocairo-1.0-0 libyuv0 fonts-noto-core && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY plugins/travel-recap-skill/skills/travel-recap-skill/ /app/
ENV PYTHONDONTWRITEBYTECODE=1
ENTRYPOINT ["python3","scripts/recap.py"]
