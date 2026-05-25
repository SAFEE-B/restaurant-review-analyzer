from flask import Flask, render_template, request, url_for
import pandas as pd
import json
import math

app = Flask(__name__)

# Load the reviews CSV file
reviews_df = pd.read_csv('reviews.csv')

# Load the JSON file with categorized reviews
with open('categorized_reviews.json', 'r') as f:
    food_service_data = json.load(f)

@app.route('/', methods=['GET', 'POST'])
def index():
    reviews = []
    restaurant_name = request.form.get('restaurant_name') or request.args.get('restaurant_name', "")
    page = int(request.args.get('page', 1))
    per_page = 20

    if restaurant_name:
        # Filter reviews for the given restaurant name
        filtered_reviews_df = reviews_df[reviews_df['Restaurant Name'].str.lower() == restaurant_name.lower()]

        if not filtered_reviews_df.empty:
            for _, row in filtered_reviews_df.iterrows():
                review_text = row["Review Content"]
                highlighted_review = review_text

                # Track if the review is categorized
                is_categorized = False

                # Highlight food-related parts
                for food_comment in food_service_data.get("Food Comments", []):
                    if food_comment in review_text:
                        highlighted_review = highlighted_review.replace(
                            food_comment, 
                            f'<span style="color: green; font-weight: bold;">{food_comment}</span>'
                        )
                        is_categorized = True

                # Highlight staff-related parts
                for staff_comment in food_service_data.get("Staff Comments", []):
                    if staff_comment in review_text:
                        highlighted_review = highlighted_review.replace(
                            staff_comment, 
                            f'<span style="color: blue; font-weight: bold;">{staff_comment}</span>'
                        )
                        is_categorized = True

                # Append only categorized reviews
                if is_categorized:
                    reviews.append(highlighted_review)
        else:
            reviews.append("<p>No reviews found for the specified restaurant.</p>")

    # Pagination logic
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
        restaurant_url = request.form.get('restaurant_url')  # Link for the selected restaurant
        competitor_url = request.form.get('competitor_url')  # Link for the competitor

        # Extract restaurant IDs (modify based on URL structure)
        restaurant_id = extract_restaurant_id(restaurant_url)
        competitor_id = extract_restaurant_id(competitor_url)

        # Scrape ratings data for both restaurants
        restaurant_data = scrape_ratings_data(restaurant_id)
        competitor_data = scrape_ratings_data(competitor_id)

        # Combine and save data for visualization
        combined_data = prepare_combined_data(restaurant_data, competitor_data)

        return render_template(
            'competitor_analysis.html', 
            combined_data=combined_data
        )
    return render_template('competitorselection.html')


if __name__ == '__main__':
    app.run(debug=True)
