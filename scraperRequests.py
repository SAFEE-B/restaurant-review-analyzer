import requests
import csv

# Define URL and headers
url = "https://www.opentable.com/dapi/fe/gql?optype=query&opname=ReviewSearchResults"

headers = {
    "Content-Type": "application/json",
    "Accept": "*/*",
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36",
    "Referer": "https://www.opentable.com/r/cafe-juanita-kirkland?originId=e157b2e6-ebef-42d7-8f31-35ca5e4f6114",
    "x-csrf-token": "8e6b3ab3-23a2-4b83-bbb8-4779b83a2caa",
    "Cookie": "OT-SessionId=e9d59d42-045c-414f-8404-55ecf6951f10; ...other cookies here..."
}

# Define payload template
payload_template = {
  "operationName": "ReviewSearchResults",
  "variables": {
    "prioritiseUserLanguage": False,
    "gpid": 0,
    "restaurantId": 322,
    "page": 1,
    "pageSize": 100,
    "searchTerm": "",
    "sortBy": "newestReview"
  },
  "extensions": {
    "persistedQuery": {
      "version": 1,
      "sha256Hash": "69e9257b5aae02ba419a2d9596b4fd1f35b6608940cf84bfb563347408ec3834"
    }
  }
}

# Open CSV file for writing
with open('reviews.csv', mode='w', newline='', encoding='utf-8') as file:
    writer = csv.writer(file)
    
    # Write the header
    writer.writerow(['Restaurant Name', 'Review Content', 'Rating - Food', 'Rating - Service', 'Rating - Ambience', 'Rating - Value', 'Rating - Overall', 'Review Date'])

    # Loop through pages (for example, 10 pages)
    for page_number in range(1, 30):  # Change 11 to the number of pages you want to fetch
        print(f"Fetching page {page_number}...")

        # Update the page number in the payload
        payload = payload_template.copy()
        payload['variables']['page'] = page_number

        # Fetch reviews for the current page
        response = requests.post(url, headers=headers, json=payload)
        
        # Check if the response is successful
        if response.status_code == 200:
            data = response.json()

            # Iterate through reviews and extract information
            for review in data['data']['restaurant']['reviewSearchResults']['reviews']:
                restaurant_name = "Café Juanita"  # You can change this if you have a dynamic name
                review_content = review['text']
                food_rating = review['rating']['food']
                service_rating = review['rating']['service']
                ambience_rating = review['rating']['ambience']
                value_rating = review['rating']['value']
                overall_rating = review['rating']['overall']
                review_date = review['submittedDateTime']

                # Write review data to the CSV
                writer.writerow([restaurant_name, review_content, food_rating, service_rating, ambience_rating, value_rating, overall_rating, review_date])

            print(f"Page {page_number} data written successfully.")
        else:
            print(f"Failed to fetch page {page_number} with status code {response.status_code}")

print("All reviews have been written to 'reviews.csv'")
