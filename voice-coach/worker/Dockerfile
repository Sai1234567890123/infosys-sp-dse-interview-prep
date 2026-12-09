FROM python:3.12-slim
WORKDIR /app
COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt
COPY interviewer.py turn_rules.py ./
# fetch the Silero VAD and turn-detector weights into the image
RUN python interviewer.py download-files
ENV PORT=8081
CMD ["python", "interviewer.py", "start"]
