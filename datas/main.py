import csv
from binance.client import Client
from datetime import datetime, timedelta

# Remplacez 'YOUR_API_KEY' et 'YOUR_API_SECRET' par vos propres clés API
api_key = 'xVAlgzREjNKfLEoGO8OI95pcDqtNjI7aL1R7GOxnrpOBApgMZkTu4Wqu5r3TDvIT'
api_secret = 'rOCL9JT22KwncxXFpbhFkWKBsnKyKUSepUzyFi7q4ggldQ95dXYT57vO7stQHMVV'

client = Client(api_key, api_secret)

def get_ethereum_data_for_one_year():
    symbol = 'ETHUSDT'
    interval = Client.KLINE_INTERVAL_1MINUTE

    end_time = datetime.now()
    start_time = end_time - timedelta(days=30)

    all_data = []

    while start_time < end_time:
        klines = client.get_klines(
            symbol=symbol,
            interval=interval,
            limit=1000,
            startTime=int(start_time.timestamp() * 1000),
            endTime=int((start_time + timedelta(minutes=1000)).timestamp() * 1000)
        )
        all_data.extend(klines)
        start_time += timedelta(minutes=1000)

    return all_data

def save_to_csv(data, filename):
    with open(filename, 'w', newline='') as csvfile:
        csv_writer = csv.writer(csvfile)
        # Écrire l'en-tête
        csv_writer.writerow(['open', 'volume'])

        # Écrire les données
        for row in data:
            csv_writer.writerow([row[1], row[5]])

if __name__ == "__main__":
    ethereum_data = get_ethereum_data_for_one_year()

    # Enregistrez les données dans un fichier CSV
    save_to_csv(ethereum_data, 'ethereum_data.csv')