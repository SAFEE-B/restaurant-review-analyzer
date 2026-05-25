# Restaurant Review Analyzer

A web application that scrapes restaurant reviews from OpenTable, categorizes them, and provides competitor analysis with rating trend visualizations.

## Features

- **Review Scraping** — Selenium-based scraper pulls reviews (content, ratings, dates) from OpenTable across multiple pages
- **Review Categorization** — Highlights food-related and staff-related comments in reviews using pre-categorized JSON data
- **Competitor Analysis** — Compare rating trends between two restaurants over time
- **Rating Visualizations** — Monthly average rating trend charts rendered with Matplotlib
- **Paginated Review Browser** — Browse categorized reviews 20 at a time

## Project Structure

```
├── app.py                  # Minimal Flask app (review browser)
├── scraperAnalysis.py      # Full Flask app with scraping + competitor analysis + visualization
├── scraper.py              # Standalone scraper (saves to CSV)
├── scraperRequests.py      # Requests-based scraper variant
├── project.ipynb           # Jupyter notebook for data exploration
├── reviews.csv             # Scraped review data
├── combined_ratings.csv    # Combined restaurant + competitor ratings
├── categorized_reviews.json# Pre-categorized food/staff comments
├── templates/              # Jinja2 HTML templates
│   ├── index.html
│   ├── competitorselection.html
│   ├── competitor_analysis.html
│   └── visualize.html
├── static/                 # Generated chart images
└── *.cpp                   # DSA implementations (graph, tree, heap, hash, stack, queue)
```

## Setup

```bash
python -m venv venv
venv\Scripts\activate       # Windows
pip install flask pandas selenium webdriver-manager beautifulsoup4 matplotlib
```

## Usage

```bash
python scraperAnalysis.py
```

Then open `http://localhost:5000` in your browser.

To scrape fresh data first:

```bash
python scraper.py
```

## DSA Components

The C++ files implement core data structures used in the project:

| File | Structure |
|------|-----------|
| `graph.cpp` | Adjacency list graph with Dijkstra's algorithm |
| `tree.cpp` / `treeCheckPartial.cpp` | Binary search tree |
| `heap.cpp` / `minHeap.cpp` / `heapify.cpp` | Min-heap / priority queue |
| `hash.cpp` | Hash table |
| `stack.cpp` | Stack |
| `queue.cpp` | Queue |
