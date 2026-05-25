from flask import Flask, render_template, request
import pandas as pd
import json
import matplotlib.pyplot as plt
import io
import math
from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.chrome.service import Service
from selenium.webdriver.chrome.options import Options
from webdriver_manager.chrome import ChromeDriverManager
from bs4 import BeautifulSoup
import time
import os
from datetime import datetime, timedelta

app = Flask(__name__)

# Load the reviews CSV file
reviews_df = pd.read_csv('reviews.csv')

# Load the JSON file with categorized reviews
with open('categorized_reviews.json', 'r') as f:
    food_service_data = json.load(f)

def scrape_ratings_data_selenium(restaurant_url):
    driver = webdriver.Chrome(service=Service(ChromeDriverManager().install()))
    reviews_data = []

    # Loop through pages (you can adjust the range if needed)
    for page_number in range(1, 100):  # Adjust the range as needed
        # Construct the URL with the page number
        url = f"{restaurant_url}?page={page_number}"
        driver.get(url)
        time.sleep(4)  # Wait for page to load

        soup = BeautifulSoup(driver.page_source, 'html.parser')

        # Extract restaurant name 
        try:
            restaurant_name = soup.find('h1', class_='xbVaJ4QYPgE-').text.strip()
        except AttributeError:
            restaurant_name="competitor"


        # Extract reviews
        reviews = soup.find_all('div', class_='MpiILQAMSSg-')
        if not reviews:
            print("No reviews found on this page.")
            break

        for review in reviews:
            review_dateStr = review.find('p', class_='iLkEeQbexGs-').text.strip() if review.find('p', class_='iLkEeQbexGs-') else "No date"
            review_ratings = review.find_all('span', class_='-y00OllFiMo-')
            review_date = parse_date(review_dateStr)
            if len(review_ratings) >= 4:
                overall = review_ratings[0].text.strip()  # Extract overall rating

                reviews_data.append({
                    'Restaurant Name': restaurant_name,
                    'Overall': overall,
                    'Date': review_date,
                })

                print({
                    'Restaurant Name': restaurant_name,
                    'Overall': overall,
                    'Date': review_date,
                })
            if "2023" in review_dateStr:
                print("Found a review with '2023' in the date. Stopping scraper.")
                driver.quit()
                return pd.DataFrame(reviews_data)
        # Check if we need to reload the page to load more reviews
        if "reload to generate reviews" in driver.page_source.lower() or "reviews could not be updated" in driver.page_source.lower():
            print("Page needs to reload to generate reviews. Refreshing the page.")
            
            driver.refresh()
            time.sleep(5)
            continue

    driver.quit()

    # Save the data to a CSV file
    df = pd.DataFrame(reviews_data)
    print("Scraping completed")
    return df
    
    
    
    
    

def prepare_combined_data(restaurant_data, competitor_data):
    restaurant_df = pd.DataFrame(restaurant_data)
    restaurant_df['source'] = 'Current Restaurant'
    print(restaurant_df)
    competitor_df = pd.DataFrame(competitor_data)
    competitor_df['source'] = 'Competitor'

    combined_df = pd.concat([restaurant_df, competitor_df], ignore_index=True)
    

    combined_df.to_csv('combined_ratings.csv', index=False)
    return combined_df





@app.route('/', methods=['GET', 'POST'])
def index():
    reviews = []
    restaurant_name = request.form.get('restaurant_name') or request.args.get('restaurant_name', "")
    page = int(request.args.get('page', 1))
    per_page = 20

    if restaurant_name:
        filtered_reviews_df = reviews_df[reviews_df['Restaurant Name'].str.lower() == restaurant_name.lower()]

        if not filtered_reviews_df.empty:
            for _, row in filtered_reviews_df.iterrows():
                review_text = row["Review Content"]
                highlighted_review = review_text

                is_categorized = False

                for food_comment in food_service_data.get("Food Comments", []):
                    if food_comment in review_text:
                        highlighted_review = highlighted_review.replace(
                            food_comment, 
                            f'<span style="color: green; font-weight: bold;">{food_comment}</span>'
                        )
                        is_categorized = True

                for staff_comment in food_service_data.get("Staff Comments", []):
                    if staff_comment in review_text:
                        highlighted_review = highlighted_review.replace(
                            staff_comment, 
                            f'<span style="color: blue; font-weight: bold;">{staff_comment}</span>'
                        )
                        is_categorized = True

                if is_categorized:
                    reviews.append(highlighted_review)
        else:
            reviews.append("<p>No reviews found for the specified restaurant.</p>")

    total_reviews = len(reviews)
    total_pages = math.ceil(total_reviews / per_page)
    start = (page - 1) * per_page
    end = start + per_page
    paginated_reviews = reviews[start:end]

    return render_template(
        'index.html', 
        reviews=paginated_reviews, 
        page=page, 
        total_pages=total_pages, 
        restaurant_name=restaurant_name
    )

@app.route('/competitor_analysis', methods=['GET', 'POST'])
def competitor_analysis():
    if request.method == 'POST':
        restaurant_url = request.form.get('restaurant_url')
        competitor_url = request.form.get('competitor_url')

        restaurant_data = scrape_ratings_data_selenium(restaurant_url)
        competitor_data = scrape_ratings_data_selenium(competitor_url)

        combined_data = prepare_combined_data(restaurant_data, competitor_data)

        return render_template('competitor_analysis.html', combined_data=combined_data)
    return render_template('competitorselection.html')

def parse_date(date_string):
    # Try to handle absolute date format first, e.g., "Dined on November 28, 2024"
    try:
        if "Dined on" in date_string:
            # Remove "Dined on" and parse the date
            date_str = date_string.replace("Dined on", "").strip()
            return pd.to_datetime(date_str)
    except Exception as e:
        print(f"Error parsing absolute date: {e}")

    # If the date format is relative, e.g., "Dined 7 days ago"
    try:
        if "Dined" in date_string and "ago" in date_string:
            days_ago = int(date_string.split()[1])  # Extract the number of days
            return datetime.now() - timedelta(days=days_ago)
    except Exception as e:
        print(f"Error parsing relative date: {e}")
    
    # Return None if it couldn't be parsed
    return None

@app.route('/visualize_ratings')
def visualize_ratings():
    # Load the combined ratings data
    combined_data = pd.read_csv('combined_ratings.csv')

    # Ensure 'Date' column is in datetime format
    combined_data['Date'] = pd.to_datetime(combined_data['Date'])

    # Extract month and year from 'Date' for grouping
    combined_data['Month_Year'] = combined_data['Date'].dt.to_period('M')

    # Group by Month_Year and Restaurant Name, then calculate average rating
    monthly_avg_ratings = combined_data.groupby(['Month_Year', 'Restaurant Name'])['Overall'].mean().reset_index()

    # Create a Matplotlib plot
    fig, ax = plt.subplots(figsize=(10, 6))

    # Plot the data for each restaurant
    for restaurant in monthly_avg_ratings['Restaurant Name'].unique():
        restaurant_data = monthly_avg_ratings[monthly_avg_ratings['Restaurant Name'] == restaurant]
        ax.plot(restaurant_data['Month_Year'].astype(str), restaurant_data['Overall'], label=restaurant, marker='o')

    # Add title and labels
    ax.set_title('Average Rating Trends by Month for Each Restaurant')
    ax.set_xlabel('Month')
    ax.set_ylabel('Average Rating')

    # Rotate x-axis labels for better readability
    plt.xticks(rotation=45)

    # Add a legend
    ax.legend()

    # Save the plot as an image file in a static folder
    image_path = os.path.join('static', 'monthly_rating_trends.png')
    plt.savefig(image_path)

    # Close the plot to free memory
    plt.close(fig)

    # Return the image on the webpage
    return render_template('visualize.html', image_path=image_path)

if __name__ == '__main__':
    app.run(debug=True)
