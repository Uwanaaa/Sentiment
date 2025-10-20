const sentimenter = require('./build/Release/sentiment');





const text = "I am happy to use this sentiment analysis tool!";

const sentimentScore = sentimenter.analyze(text);

console.log(`Sentiment Score: ${sentimentScore}`);