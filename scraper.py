from selenium import webdriver
from selenium.webdriver.chrome.service import Service
from selenium.webdriver.chrome.options import Options
from webdriver_manager.chrome import ChromeDriverManager
from bs4 import BeautifulSoup
import pandas as pd
import time

# Setup Selenium WebDriver
driver = webdriver.Chrome(service=Service(ChromeDriverManager().install()))

# Initialize storage for data
reviews_data = []

# Loop to go through multiple pages
for page_number in range(1, 200):  # Change the range for how many pages you want to scrape
    # Construct the URL with the updated page number
    url = f"https://www.opentable.com/r/cafe-juanita-kirkland?page={page_number}"
    driver.get(url)

    # Wait for the page to load fully
    time.sleep(4)

    # Get page source and parse with BeautifulSoup
    soup = BeautifulSoup(driver.page_source, 'html.parser')

    # Extract restaurant name
    restaurant_name = soup.find('h1', class_='xbVaJ4QYPgE-').text.strip()

    # Extract reviews
    reviews = soup.find_all('div', class_='MpiILQAMSSg-')
    for review in reviews:
        review_content = review.find('div', class_='_6rFG6U7PA6M-').text.strip()
        review_date = review.find('p', class_='iLkEeQbexGs-').text.strip()
        review_ratings = review.find_all('span', class_='-y00OllFiMo-')
        
        if len(review_ratings) >= 4:
            Food = review_ratings[1].text.strip()
            overall = review_ratings[0].text.strip()
            service = review_ratings[2].text.strip()
            ambiance = review_ratings[3].text.strip()
        
            reviews_data.append({
                'Restaurant Name': restaurant_name,
                'Review Content': review_content,
                'Overall': overall,
                'Food': Food,
                'Service': service,
                'Ambiance': ambiance,
                'Date': review_date,
            })
        
            print({
                'Restaurant Name': restaurant_name,
                'Review Content': review_content,
                'Overall': overall,
                'Food': Food,
                'Service': service,
                'Ambiance': ambiance,
                'Date': review_date,
            })

    # Check if the page loaded correctly
    if "reload to generate reviews" in driver.page_source.lower() or "reviews could not be updated" in driver.page_source.lower():
        print("Page needs to reload to generate reviews. Refreshing the page.")
        driver.refresh()
        time.sleep(5)  # Give time for the page to reload
        continue

# Save the data to a CSV file
df = pd.DataFrame(reviews_data)
df.to_csv('restaurant_reviews.csv', index=False)

# Close the browser
driver.quit()

print("Scraping completed. Data saved to restaurant_reviews.csv.")
