const sentimenter = require('./build/Release/sentiment');





const text = "Gbese.";

const sentimentScore = sentimenter.analyze(text);

console.log(`Sentiment Score: ${sentimentScore.score}`);
console.log(`Sentiment: ${sentimentScore.sentiment}`);